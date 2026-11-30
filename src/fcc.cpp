// fcc: C for the unSP (see include/furby/fcc.h). Recursive-descent parser -> AST -> accumulator code
// generator (R1, R1:R2 for 32-bit; intermediate values on the stack), branch relaxation, then text in the
// assembler's syntax. Runtime routines (division, 32-bit multiply) are written in C and compiled with the
// unit when it uses them.
#include "furby/fcc.h"

#include <cctype>
#include <cstdio>
#include <functional>
#include <memory>
#include <set>
#include <sstream>

#include "furby/unsp_dis.h"

namespace furby::fcc {
namespace {

// ------------------------------------------------------------------ lexer
struct Tok {
  enum K { Id, Num, Str, Punct, End } k = End;
  std::string s;
  long long v = 0;
  int line = 1;
};

struct CompileError {
  int line;
  std::string msg;
};
[[noreturn]] void fail(int line, const std::string& m) { throw CompileError{line, m}; }

std::vector<Tok> lex(const std::string& src) {
  std::vector<Tok> out;
  std::map<std::string, std::vector<Tok>> defs;
  int line = 1;
  size_t i = 0;
  const size_t n = src.size();
  auto push = [&](Tok t) {
    if (t.k == Tok::Id) {
      auto d = defs.find(t.s);
      if (d != defs.end()) {
        for (Tok x : d->second) { x.line = t.line; out.push_back(x); }
        return;
      }
    }
    out.push_back(t);
  };
  bool line_start = true;
  while (i < n) {
    const char c = src[i];
    if (c == '\n') { ++line; ++i; line_start = true; continue; }
    if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
    if (c == '/' && i + 1 < n && src[i + 1] == '/') { while (i < n && src[i] != '\n') ++i; continue; }
    if (c == '/' && i + 1 < n && src[i + 1] == '*') {
      i += 2;
      while (i + 1 < n && !(src[i] == '*' && src[i + 1] == '/')) { if (src[i] == '\n') ++line; ++i; }
      i += 2;
      continue;
    }
    if (c == '#' && line_start) {  // #define NAME tokens (object-like); other directives are ignored
      size_t e = i;
      while (e < n && src[e] != '\n') ++e;
      std::string d = src.substr(i + 1, e - i - 1);
      std::istringstream ds(d);
      std::string kw, name;
      ds >> kw >> name;
      if (kw == "define" && !name.empty()) {
        std::string rest;
        std::getline(ds, rest);
        const std::vector<Tok> body = lex(rest);
        defs[name] = std::vector<Tok>(body.begin(), body.end() - 1);
      }
      i = e;
      continue;
    }
    line_start = false;
    Tok t;
    t.line = line;
    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
      size_t e = i;
      while (e < n && (std::isalnum(static_cast<unsigned char>(src[e])) || src[e] == '_')) ++e;
      t.k = Tok::Id;
      t.s = src.substr(i, e - i);
      i = e;
      push(t);
      continue;
    }
    if (std::isdigit(static_cast<unsigned char>(c))) {
      size_t e = i;
      while (e < n && (std::isalnum(static_cast<unsigned char>(src[e])))) ++e;
      std::string s = src.substr(i, e - i);
      while (!s.empty() && (s.back() == 'u' || s.back() == 'U' || s.back() == 'l' || s.back() == 'L')) s.pop_back();
      t.k = Tok::Num;
      try {
        size_t used = 0;
        t.v = std::stoll(s, &used, 0);
        if (used != s.size()) fail(line, "bad number " + s);
      } catch (const CompileError&) {
        throw;
      } catch (...) {
        fail(line, "bad number " + s);
      }
      i = e;
      push(t);
      continue;
    }
    if (c == '\'') {
      if (i + 2 < n && src[i + 1] == '\\' && i + 3 < n) {
        const char e = src[i + 2];
        t.v = e == 'n' ? 10 : e == 't' ? 9 : e == '0' ? 0 : e;
        i += 4;
      } else {
        t.v = static_cast<unsigned char>(src[i + 1]);
        i += 3;
      }
      t.k = Tok::Num;
      push(t);
      continue;
    }
    if (c == '"') {
      size_t e = i + 1;
      while (e < n && src[e] != '"' && src[e] != '\n') ++e;
      t.k = Tok::Str;
      t.s = src.substr(i + 1, e - i - 1);
      i = e + 1;
      push(t);
      continue;
    }
    static const char* const P3[] = {"<<=", ">>=", nullptr};
    static const char* const P2[] = {"==", "!=", "<=", ">=", "&&", "||", "<<", ">>", "++", "--", "+=", "-=",
                                     "*=", "/=", "%=", "&=", "|=", "^=", "->", nullptr};
    t.k = Tok::Punct;
    bool done = false;
    for (int k = 0; P3[k] && !done; ++k)
      if (src.compare(i, 3, P3[k]) == 0) { t.s = P3[k]; i += 3; done = true; }
    for (int k = 0; P2[k] && !done; ++k)
      if (src.compare(i, 2, P2[k]) == 0) { t.s = P2[k]; i += 2; done = true; }
    if (!done) { t.s = std::string(1, c); ++i; }
    push(t);
  }
  Tok e;
  e.line = line;
  out.push_back(e);
  return out;
}

// ------------------------------------------------------------------ types / AST
struct Type {
  int b = 1;  // 0 void, 1 u16, 2 s16, 3 u32, 4 s32
  int ptr = 0;
  int arr = -1;
  bool cst = false;
  bool is_void() const { return b == 0 && ptr == 0 && arr < 0; }
  bool is_ptr() const { return ptr > 0 || arr >= 0; }
  bool is32() const { return !is_ptr() && (b == 3 || b == 4); }
  bool sign() const { return !is_ptr() && (b == 2 || b == 4); }
  int scalar_words() const { return ptr > 0 ? 1 : (b >= 3 ? 2 : (b == 0 ? 0 : 1)); }
  int words() const { return arr >= 0 ? arr * scalar_words() : scalar_words(); }
  Type pointee() const {
    Type t = *this;
    if (arr >= 0) t.arr = -1;
    else if (ptr > 0) --t.ptr;
    return t;
  }
  int stride() const { return std::max(1, pointee().words()); }
};
Type T16() { return Type{}; }
Type TS16() { Type t; t.b = 2; return t; }

struct Expr;
using EP = std::shared_ptr<Expr>;
struct Expr {
  enum K { Num, Var, Str, Bin, Un, Assign, Call, Index, Cond, Cast, Post, Pre } k = Num;
  std::string op, name;
  long long v = 0;
  std::vector<EP> a;
  Type cast;
  int line = 0;
};
struct Stmt;
using SP = std::shared_ptr<Stmt>;
struct Stmt {
  enum K { ExprS, If, While, Do, For, Ret, Brk, Cont, Block, Decl, Goto, Label, Switch, Case, Default, Asm, Empty } k = Empty;
  EP e, e2, e3;
  SP s1, s2;
  std::vector<SP> body;
  std::string name;
  Type t;
  long long v = 0;
  std::vector<EP> init;
  int line = 0;
  int slot = -1;
};
struct Param {
  std::string name;
  Type t;
};
struct FuncDef {
  std::string name;
  Type ret;
  std::vector<Param> params;
  SP body;  // null = prototype
  int line = 0;
  bool hook = false;
  uint32_t hook_addr = 0;
};
struct GlobalDef {
  std::string name;
  Type t;
  std::vector<EP> init;
  std::string str;
  bool has_str = false;
  bool at = false;
  uint32_t addr = 0;
  int line = 0;
};

// ------------------------------------------------------------------ parser
struct Parser {
  std::vector<Tok> t;
  size_t p = 0;
  std::vector<FuncDef> funcs;
  std::vector<GlobalDef> globals;

  const Tok& cur() const { return t[p]; }
  bool is(const char* s) const { return (cur().k == Tok::Punct || cur().k == Tok::Id) && cur().s == s; }
  bool accept(const char* s) {
    if (!is(s)) return false;
    ++p;
    return true;
  }
  void expect(const char* s) {
    if (!accept(s)) fail(cur().line, std::string("expected '") + s + "'" + (cur().s.empty() ? "" : " before '" + cur().s + "'"));
  }
  std::string ident() {
    if (cur().k != Tok::Id) fail(cur().line, "expected a name");
    return t[p++].s;
  }
  bool is_type_start() const {
    if (cur().k != Tok::Id) return false;
    static const std::set<std::string> kw = {"void", "u16", "s16", "u32", "s32", "int", "unsigned", "signed", "short",
                                             "long", "char", "const", "volatile", "u8", "s8", "static"};
    return kw.count(cur().s) > 0;
  }
  Type base_type() {
    Type ty;
    bool uns = false, sgn = false, lng = false, any = false, vd = false;
    int explicit_b = 0;
    while (cur().k == Tok::Id) {
      const std::string& s = cur().s;
      if (s == "const") ty.cst = true;
      else if (s == "volatile" || s == "static") {}
      else if (s == "unsigned") uns = true;
      else if (s == "signed") sgn = true;
      else if (s == "long") lng = true;
      else if (s == "int" || s == "short" || s == "char") {}
      else if (s == "void") vd = true;
      else if (s == "u16" || s == "u8") explicit_b = 1;
      else if (s == "s16" || s == "s8") explicit_b = 2;
      else if (s == "u32") explicit_b = 3;
      else if (s == "s32") explicit_b = 4;
      else break;
      any = true;
      ++p;
    }
    if (!any) fail(cur().line, "expected a type");
    if (vd) ty.b = 0;
    else if (explicit_b) ty.b = explicit_b;
    else if (lng) ty.b = uns ? 3 : 4;
    else ty.b = uns ? 1 : 2;
    (void)sgn;
    while (accept("*")) ++ty.ptr;
    return ty;
  }
  long long const_int() {
    EP e = expr();
    long long v;
    if (!fold(e, &v)) fail(e->line, "a constant is needed here");
    return v;
  }
  static bool fold(const EP& e, long long* v) {
    long long a, b;
    switch (e->k) {
      case Expr::Num: *v = e->v; return true;
      case Expr::Un:
        if (!fold(e->a[0], &a)) return false;
        if (e->op == "-") *v = -a;
        else if (e->op == "~") *v = ~a;
        else if (e->op == "!") *v = !a;
        else if (e->op == "+") *v = a;
        else return false;
        return true;
      case Expr::Cast: return fold(e->a[0], v);
      case Expr::Bin:
        if (!fold(e->a[0], &a) || !fold(e->a[1], &b)) return false;
        if (e->op == "+") *v = a + b;
        else if (e->op == "-") *v = a - b;
        else if (e->op == "*") *v = a * b;
        else if (e->op == "/" && b) *v = a / b;
        else if (e->op == "%" && b) *v = a % b;
        else if (e->op == "<<") *v = a << (b & 31);
        else if (e->op == ">>") *v = a >> (b & 31);
        else if (e->op == "&") *v = a & b;
        else if (e->op == "|") *v = a | b;
        else if (e->op == "^") *v = a ^ b;
        else return false;
        return true;
      default: return false;
    }
  }

  void program() {
    while (cur().k != Tok::End) {
      bool hook = false, at = false;
      uint32_t addr = 0;
      const int line = cur().line;
      for (;;) {
        if (accept("__hook")) { expect("("); addr = uint32_t(const_int()); expect(")"); hook = true; continue; }
        if (accept("__at")) { expect("("); addr = uint32_t(const_int()); expect(")"); at = true; continue; }
        break;
      }
      Type bt = base_type();
      Type ty = bt;
      std::string name = ident();
      if (accept("(")) {
        FuncDef f;
        f.name = name;
        f.ret = ty;
        f.line = line;
        f.hook = hook;
        f.hook_addr = addr;
        if (!accept(")")) {
          if (is("void") && t[p + 1].s == ")") { ++p; expect(")"); }
          else {
            do {
              Param pr;
              pr.t = base_type();
              if (cur().k == Tok::Id) pr.name = ident();
              if (accept("[")) { accept("]"); ++pr.t.ptr; }
              f.params.push_back(pr);
            } while (accept(","));
            expect(")");
          }
        }
        if (!accept(";")) f.body = block();
        funcs.push_back(f);
        continue;
      }
      for (;;) {
        GlobalDef g;
        g.name = name;
        g.t = ty;
        g.line = line;
        g.at = at;
        g.addr = addr;
        if (accept("[")) {
          g.t.arr = is("]") ? 0 : int(const_int());
          expect("]");
        }
        if (accept("=")) {
          if (cur().k == Tok::Str) { g.str = cur().s; g.has_str = true; ++p; }
          else if (accept("{")) {
            if (!is("}")) do { g.init.push_back(assign()); } while (accept(",") && !is("}"));
            expect("}");
          } else {
            g.init.push_back(assign());
          }
        }
        if (g.t.arr == 0) g.t.arr = g.has_str ? int(g.str.size()) + 1 : int(g.init.size());
        globals.push_back(g);
        if (!accept(",")) break;
        ty = bt;
        while (accept("*")) ++ty.ptr;
        name = ident();
      }
      expect(";");
    }
  }
  SP block() {
    auto s = std::make_shared<Stmt>();
    s->k = Stmt::Block;
    s->line = cur().line;
    expect("{");
    while (!accept("}")) {
      if (cur().k == Tok::End) fail(cur().line, "missing '}'");
      s->body.push_back(stmt());
    }
    return s;
  }
  SP stmt() {
    auto s = std::make_shared<Stmt>();
    s->line = cur().line;
    if (is("{")) return block();
    if (is_type_start()) {  // declaration(s): a block of Decl statements
      Type bt = base_type();
      auto blk = std::make_shared<Stmt>();
      blk->k = Stmt::Block;
      blk->name = "decls";  // (no new scope)
      Type ty = bt;
      for (;;) {
        auto d = std::make_shared<Stmt>();
        d->k = Stmt::Decl;
        d->line = cur().line;
        d->name = ident();
        d->t = ty;
        if (accept("[")) { d->t.arr = int(const_int()); expect("]"); }
        if (accept("=")) {
          if (accept("{")) {
            if (!is("}")) do { d->init.push_back(assign()); } while (accept(",") && !is("}"));
            expect("}");
          } else {
            d->e = assign();
          }
        }
        blk->body.push_back(d);
        if (!accept(",")) break;
        ty = bt;
        while (accept("*")) ++ty.ptr;
      }
      expect(";");
      return blk;
    }
    if (accept("if")) {
      s->k = Stmt::If;
      expect("(");
      s->e = expr();
      expect(")");
      s->s1 = stmt();
      if (accept("else")) s->s2 = stmt();
      return s;
    }
    if (accept("while")) {
      s->k = Stmt::While;
      expect("(");
      s->e = expr();
      expect(")");
      s->s1 = stmt();
      return s;
    }
    if (accept("do")) {
      s->k = Stmt::Do;
      s->s1 = stmt();
      expect("while");
      expect("(");
      s->e = expr();
      expect(")");
      expect(";");
      return s;
    }
    if (accept("for")) {
      s->k = Stmt::For;
      expect("(");
      if (!accept(";")) {
        if (is_type_start()) s->s2 = stmt();  // declaration (consumes ';')
        else { s->e = expr(); expect(";"); }
      }
      if (!is(";")) s->e2 = expr();
      expect(";");
      if (!is(")")) s->e3 = expr();
      expect(")");
      s->s1 = stmt();
      return s;
    }
    if (accept("switch")) {
      s->k = Stmt::Switch;
      expect("(");
      s->e = expr();
      expect(")");
      s->s1 = stmt();
      return s;
    }
    if (accept("case")) {
      s->k = Stmt::Case;
      s->v = const_int();
      expect(":");
      return s;
    }
    if (accept("default")) { s->k = Stmt::Default; expect(":"); return s; }
    if (accept("return")) {
      s->k = Stmt::Ret;
      if (!is(";")) s->e = expr();
      expect(";");
      return s;
    }
    if (accept("break")) { s->k = Stmt::Brk; expect(";"); return s; }
    if (accept("continue")) { s->k = Stmt::Cont; expect(";"); return s; }
    if (accept("goto")) { s->k = Stmt::Goto; s->name = ident(); expect(";"); return s; }
    if (accept("asm")) {
      s->k = Stmt::Asm;
      expect("(");
      while (cur().k == Tok::Str) { s->name += t[p++].s + "\n"; }
      expect(")");
      expect(";");
      return s;
    }
    if (accept(";")) return s;
    if (cur().k == Tok::Id && t[p + 1].s == ":" ) {
      s->k = Stmt::Label;
      s->name = ident();
      expect(":");
      return s;
    }
    s->k = Stmt::ExprS;
    s->e = expr();
    expect(";");
    return s;
  }
  EP mk(Expr::K k, int line) {
    auto e = std::make_shared<Expr>();
    e->k = k;
    e->line = line;
    return e;
  }
  EP expr() {
    EP e = assign();
    while (is(",")) {  // comma operator: evaluate left, keep right
      const int line = cur().line;
      ++p;
      EP r = assign();
      EP c = mk(Expr::Bin, line);
      c->op = ",";
      c->a = {e, r};
      e = c;
    }
    return e;
  }
  EP assign() {
    EP l = cond();
    static const std::set<std::string> ops = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="};
    if (cur().k == Tok::Punct && ops.count(cur().s)) {
      EP e = mk(Expr::Assign, cur().line);
      e->op = t[p++].s;
      e->a = {l, assign()};
      return e;
    }
    return l;
  }
  EP cond() {
    EP c = binary(0);
    if (is("?")) {
      EP e = mk(Expr::Cond, cur().line);
      ++p;
      EP a = expr();
      expect(":");
      e->a = {c, a, cond()};
      return e;
    }
    return c;
  }
  static int prec(const std::string& op) {
    static const std::map<std::string, int> P = {{"||", 1}, {"&&", 2}, {"|", 3}, {"^", 4}, {"&", 5}, {"==", 6}, {"!=", 6},
                                                 {"<", 7}, {">", 7}, {"<=", 7}, {">=", 7}, {"<<", 8}, {">>", 8},
                                                 {"+", 9}, {"-", 9}, {"*", 10}, {"/", 10}, {"%", 10}};
    auto it = P.find(op);
    return it == P.end() ? -1 : it->second;
  }
  EP binary(int minp) {
    EP l = unary();
    for (;;) {
      if (cur().k != Tok::Punct) return l;
      const int pr = prec(cur().s);
      if (pr < 0 || pr <= minp - 1 || pr < minp) return l;
      EP e = mk(Expr::Bin, cur().line);
      e->op = t[p++].s;
      e->a = {l, binary(pr + 1)};
      l = e;
    }
  }
  EP unary() {
    const int line = cur().line;
    if (cur().k == Tok::Punct) {
      const std::string s = cur().s;
      if (s == "-" || s == "~" || s == "!" || s == "*" || s == "&" || s == "+") {
        ++p;
        EP e = mk(Expr::Un, line);
        e->op = s;
        e->a = {unary()};
        return e;
      }
      if (s == "++" || s == "--") {
        ++p;
        EP e = mk(Expr::Pre, line);
        e->op = s;
        e->a = {unary()};
        return e;
      }
      if (s == "(" && t[p + 1].k == Tok::Id) {
        const size_t save = p;
        ++p;
        if (is_type_start()) {
          Type ty = base_type();
          expect(")");
          EP e = mk(Expr::Cast, line);
          e->cast = ty;
          e->a = {unary()};
          return e;
        }
        p = save;
      }
    }
    if (accept("sizeof")) {
      expect("(");
      long long w = 1;
      if (is_type_start()) w = base_type().words();
      else {
        EP x = expr();  // resolved by the code generator (needs the variable's type)
        EP e = mk(Expr::Call, line);
        e->name = "__sizeof";
        e->a = {x};
        expect(")");
        return e;
      }
      expect(")");
      EP e = mk(Expr::Num, line);
      e->v = w;
      return e;
    }
    return postfix(primary());
  }
  EP primary() {
    const Tok& k = cur();
    if (k.k == Tok::Num) { EP e = mk(Expr::Num, k.line); e->v = k.v; ++p; return e; }
    if (k.k == Tok::Str) { EP e = mk(Expr::Str, k.line); e->name = k.s; ++p; return e; }
    if (k.k == Tok::Id) { EP e = mk(Expr::Var, k.line); e->name = k.s; ++p; return e; }
    if (accept("(")) { EP e = expr(); expect(")"); return e; }
    fail(k.line, "unexpected '" + k.s + "'");
  }
  EP postfix(EP e) {
    for (;;) {
      const int line = cur().line;
      if (accept("(")) {
        EP c = mk(Expr::Call, line);
        if (e->k != Expr::Var) fail(line, "only named functions can be called");
        c->name = e->name;
        if (!accept(")")) {
          do { c->a.push_back(assign()); } while (accept(","));
          expect(")");
        }
        e = c;
      } else if (accept("[")) {
        EP x = mk(Expr::Index, line);
        x->a = {e, expr()};
        expect("]");
        e = x;
      } else if (is("++") || is("--")) {
        EP x = mk(Expr::Post, line);
        x->op = t[p++].s;
        x->a = {e};
        e = x;
      } else {
        return e;
      }
    }
  }
};

// ------------------------------------------------------------------ code generator
struct Var {
  Type t;
  enum Kind { Frame, Ram, Const, Folded } kind = Frame;
  int off = 0;          // Frame
  uint32_t addr = 0;    // Ram
  std::string label;    // Const
  long long value = 0;  // Folded
};
struct FnSig {
  Type ret;
  std::vector<Type> params;
  std::string label;
  bool known = false;      // declared or defined in C
  bool defined = false;    // has a body in this unit (else: a prototype of a firmware function)
  bool unchecked = false;  // prototype with () : any arguments
};

std::string inverse(const std::string& j) {
  static const std::map<std::string, std::string> inv = {{"je", "jne"}, {"jne", "je"}, {"jcc", "jcs"}, {"jcs", "jcc"},
                                                         {"jbe", "ja"}, {"ja", "jbe"}, {"jss", "jsc"}, {"jsc", "jss"},
                                                         {"jle", "jg"}, {"jg", "jle"}};
  return inv.at(j);
}

struct Gen {
  const Env& env;
  Unit& unit;
  std::vector<std::string> L;  // output lines; "@J cond label" = branch to relax, "label:" labels
  std::map<std::string, Var> globals;
  std::map<std::string, FnSig> fns;
  std::vector<std::map<std::string, Var>> scopes;
  std::vector<std::string> data;  // constant data lines
  int nlab = 0, nloc = 0;
  std::string fn_label, ret_label;
  Type fn_ret;
  std::vector<std::string> brk, cont;
  std::map<std::string, std::string> user_labels;
  std::set<std::string> used_runtime;
  uint32_t ram_next;

  Gen(const Env& e, Unit& u) : env(e), unit(u), ram_next(e.ram_lo) {}

  std::string lab(const std::string& hint = "L") { return fn_label + "__" + hint + std::to_string(nlab++); }
  void e(const std::string& s) { L.push_back("    " + s); }
  void label(const std::string& s) { L.push_back(s + ":"); }
  void jmp(const std::string& c, const std::string& target) { L.push_back("@J " + c + " " + target); }
  static std::string hex(uint32_t v, int w = 4) {
    char b[16];
    std::snprintf(b, sizeof b, "0x%0*X", w, v);
    return b;
  }
  static std::string R(int r) { return "R" + std::to_string(r); }

  // Constant folding that agrees with the generated code: only operations that are exact modulo 2^16
  // (or 2^32): + - * & | ^ ~ and negation, casts. Division, shifts and comparisons are left to the CPU.
  bool fold16(const EP& x, long long* v) {
    long long a, b;
    switch (x->k) {
      case Expr::Num: *v = x->v; return true;
      case Expr::Var: {
        Var* p = find_var(x->name);
        if (p && p->kind == Var::Folded) { *v = p->value; return true; }
        return false;
      }
      case Expr::Cast:
        if (!fold16(x->a[0], &a)) return false;
        *v = x->cast.is32() ? a : (x->cast.sign() ? int16_t(a) : uint16_t(a));
        return true;
      case Expr::Un:
        if (!fold16(x->a[0], &a)) return false;
        if (x->op == "-") *v = -a;
        else if (x->op == "~") *v = ~a;
        else if (x->op == "+") *v = a;
        else return false;
        return true;
      case Expr::Bin:
        if (x->op != "+" && x->op != "-" && x->op != "*" && x->op != "&" && x->op != "|" && x->op != "^") return false;
        if (!fold16(x->a[0], &a) || !fold16(x->a[1], &b)) return false;
        *v = x->op == "+" ? a + b : x->op == "-" ? a - b : x->op == "*" ? a * b : x->op == "&" ? a & b : x->op == "|" ? a | b : a ^ b;
        return true;
      default: return false;
    }
  }

  // ---- names
  Var* find_var(const std::string& n) {
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) {
      auto f = it->find(n);
      if (f != it->end()) return &f->second;
    }
    auto g = globals.find(n);
    if (g != globals.end()) return &g->second;
    return nullptr;
  }
  bool implicit_ram(const std::string& n, uint32_t* a) const {  // g_XXXX / io_XXXX / register names
    if (n.size() == 6 && (n.rfind("g_", 0) == 0) ) {
      char* e;
      const unsigned long v = std::strtoul(n.c_str() + 2, &e, 16);
      if (!*e) { *a = uint32_t(v); return true; }
    }
    if (n.size() == 7 && n.rfind("io_", 0) == 0) {
      char* e;
      const unsigned long v = std::strtoul(n.c_str() + 3, &e, 16);
      if (!*e) { *a = uint32_t(v); return true; }
    }
    auto it = env.io_names.find(n);
    if (it != env.io_names.end()) { *a = it->second; return true; }
    return false;
  }
  Var var(const Expr& x) {
    if (Var* v = find_var(x.name)) return *v;
    uint32_t a;
    if (implicit_ram(x.name, &a)) {
      Var v;
      v.kind = Var::Ram;
      v.addr = a;
      return v;
    }
    fail(x.line, "unknown name '" + x.name + "'");
  }
  std::string call_target(const std::string& n, int line) {
    auto f = fns.find(n);
    if (f != fns.end() && f->second.defined) return f->second.label;
    if (n.size() == 8 && n.rfind("F_", 0) == 0) return n;
    if (env.labels.count(n)) return n;
    if (n.rfind("asm_", 0) == 0) return n;  // routine written in assembly (same script, label asm_<name>)
    fail(line, "unknown function '" + n + "'");
  }

  // ---- types
  Type type_of(const EP& x) {
    switch (x->k) {
      case Expr::Num: {
        Type t;
        if (x->v >= -32768 && x->v <= 32767) t.b = 2;
        else if (x->v >= 0 && x->v <= 0xFFFF) t.b = 1;
        else t.b = (x->v >= 0 && x->v <= 0xFFFFFFFFLL) ? 3 : 4;
        return t;
      }
      case Expr::Var: return var(*x).t;
      case Expr::Str: fail(x->line, "a string only goes into a const array");
      case Expr::Cast: return x->cast;
      case Expr::Assign: return type_of(x->a[0]);
      case Expr::Post: case Expr::Pre: return type_of(x->a[0]);
      case Expr::Cond: return arith(type_of(x->a[1]), type_of(x->a[2]));
      case Expr::Index: {
        Type t = type_of(x->a[0]);
        if (!t.is_ptr()) fail(x->line, "indexing something that isn't an array or pointer");
        return t.pointee();
      }
      case Expr::Call: {
        if (x->name == "far_read") return T16();
        if (x->name == "far_addr") { Type t; t.b = 3; return t; }
        if (x->name == "far_write") return Type{0};
        if (x->name == "__mulu" ) { Type t; t.b = 3; return t; }
        if (x->name == "__sizeof") return T16();
        auto f = fns.find(x->name);
        if (f != fns.end() && f->second.known) return f->second.ret;
        return T16();
      }
      case Expr::Un: {
        Type t = type_of(x->a[0]);
        if (x->op == "*") {
          if (!t.is_ptr()) fail(x->line, "* of something that isn't a pointer");
          return t.pointee();
        }
        if (x->op == "&") {
          Type p = t;
          if (p.arr >= 0) { p.arr = -1; }
          ++p.ptr;
          return p;
        }
        if (x->op == "!") return TS16();
        if (t.arr >= 0) { t.arr = -1; ++t.ptr; }
        return promote(t);
      }
      case Expr::Bin: {
        const std::string& o = x->op;
        if (o == ",") return type_of(x->a[1]);
        if (o == "&&" || o == "||" || o == "==" || o == "!=" || o == "<" || o == ">" || o == "<=" || o == ">=") return TS16();
        Type a = type_of(x->a[0]), b = type_of(x->a[1]);
        if (a.arr >= 0) { a.arr = -1; ++a.ptr; }
        if (b.arr >= 0) { b.arr = -1; ++b.ptr; }
        if (o == "<<" || o == ">>") return promote(a);
        if (a.is_ptr() && b.is_ptr() && o == "-") return TS16();
        if (a.is_ptr()) return a;
        if (b.is_ptr() && o == "+") return b;
        return arith(a, b);
      }
    }
    return T16();
  }
  static Type promote(Type t) {
    t.cst = false;
    return t;
  }
  static Type arith(Type a, Type b) {
    if (a.is_ptr()) return a;
    if (b.is_ptr()) return b;
    Type t;
    const bool w = a.is32() || b.is32();
    const bool u = (a.b == 1 || a.b == 3) || (b.b == 1 || b.b == 3);
    t.b = w ? (u ? 3 : 4) : (u ? 1 : 2);
    if (a.b == 0 || b.b == 0) t.b = 1;
    return t;
  }

  // ---- loads / stores
  void imm(int r, uint32_t v) {
    v &= 0xFFFF;
    if (v < 64) e("ld " + R(r) + ", #" + std::to_string(v));
    else e("ld " + R(r) + " = " + R(r) + ", #" + hex(v));
  }
  void frame_addr(int r, int off) { e("add " + R(r) + " = BP, #" + hex(uint32_t(off) & 0xFFFF)); }
  void ld_frame(int r, int off) {
    if (off >= 0 && off < 64) e("ld " + R(r) + ", [BP+" + std::to_string(off) + "]");
    else { frame_addr(4, off); e("ld " + R(r) + ", [R4]"); }
  }
  void st_frame(int r, int off) {
    if (off >= 0 && off < 64) e("st " + R(r) + ", [BP+" + std::to_string(off) + "]");
    else { const int s = r == 4 ? 3 : 4; frame_addr(s, off); e("st " + R(r) + ", [" + R(s) + "]"); }
  }
  void ld_abs(int r, uint32_t a) { e("ld " + R(r) + " = " + R(r) + ", [" + hex(a) + "]"); }
  void st_abs(int r, uint32_t a) { e("st " + R(r) + ", [" + hex(a) + "]"); }
  void push(int a, int b) { e("push " + R(a) + "-" + R(b) + " to [SP]"); }
  void pop(int a, int b) { e("pop " + R(a) + "-" + R(b) + " from [SP]"); }
  void mov(int d, int s) { if (d != s) e("ld " + R(d) + ", " + R(s)); }

  // An lvalue: direct (frame / RAM word) or by address (left in R3 by lvalue_addr)
  struct LV {
    enum K { Frame, Ram, Ptr } k = Frame;
    int off = 0;
    uint32_t addr = 0;
    Type t;
  };
  LV lvalue(const EP& x) {  // may emit code (Ptr: address in R1)
    LV lv;
    lv.t = type_of(x);
    if (x->k == Expr::Var) {
      Var v = var(*x);
      if (v.t.cst || v.kind == Var::Const || v.kind == Var::Folded) fail(x->line, "'" + x->name + "' is const");
      if (v.t.arr >= 0) fail(x->line, "can't assign to an array");
      if (v.kind == Var::Frame) { lv.k = LV::Frame; lv.off = v.off; return lv; }
      lv.k = LV::Ram;
      lv.addr = v.addr;
      return lv;
    }
    if (x->k == Expr::Un && x->op == "*") {
      gen(x->a[0]);
      lv.k = LV::Ptr;
      return lv;
    }
    if (x->k == Expr::Index) {
      Type bt = type_of(x->a[0]);
      if (x->a[0]->k == Expr::Var && var(*x->a[0]).kind == Var::Const) fail(x->line, "const tables are read-only");
      (void)bt;
      index_addr(x);
      lv.k = LV::Ptr;
      return lv;
    }
    fail(x->line, "not something that can be assigned");
  }
  void load_lv(const LV& lv) {  // -> R1 (R1:R2); Ptr: address in R1
    if (lv.k == LV::Frame) {
      ld_frame(1, lv.off);
      if (lv.t.is32()) ld_frame(2, lv.off + 1);
    } else if (lv.k == LV::Ram) {
      ld_abs(1, lv.addr);
      if (lv.t.is32()) ld_abs(2, lv.addr + 1);
    } else {
      if (lv.t.is32()) { mov(3, 1); e("ld R1, [R3++]"); e("ld R2, [R3]"); }
      else e("ld R1, [R1]");
    }
  }
  void store_lv(const LV& lv, int addr_reg = 3) {  // value R1 (R1:R2); Ptr: address in addr_reg
    if (lv.k == LV::Frame) {
      st_frame(1, lv.off);
      if (lv.t.is32()) st_frame(2, lv.off + 1);
    } else if (lv.k == LV::Ram) {
      st_abs(1, lv.addr);
      if (lv.t.is32()) st_abs(2, lv.addr + 1);
    } else {
      if (lv.t.is32()) { e("st R1, [" + R(addr_reg) + "++]"); e("st R2, [" + R(addr_reg) + "]"); }
      else e("st R1, [" + R(addr_reg) + "]");
    }
  }

  // address of x[i] -> R1 (near pointers / local and RAM arrays)
  void index_addr(const EP& x) {
    Type bt = type_of(x->a[0]);
    const int stride = bt.stride();
    long long k;
    if (fold16(x->a[1], &k)) {
      addr_of_base(x->a[0]);
      if (k != 0) add_const(1, uint32_t(k * stride));
      return;
    }
    gen(x->a[1]);
    if (type_of(x->a[1]).is32()) { /* low word */ }
    scale(stride);
    push(1, 1);
    addr_of_base(x->a[0]);
    pop(2, 2);
    e("add R1, R2");
  }
  void addr_of_base(const EP& b) {  // array -> its address, pointer -> its value
    Type t = type_of(b);
    if (t.arr >= 0 && b->k == Expr::Var) {
      Var v = var(*b);
      if (v.kind == Var::Frame) frame_addr(1, v.off);
      else if (v.kind == Var::Ram) imm(1, v.addr);
      else fail(b->line, "const tables are indexed directly");
      return;
    }
    gen(b);
  }
  void add_const(int r, uint32_t k) {
    k &= 0xFFFF;
    if (!k) return;
    if (k < 64) e("add " + R(r) + ", #" + std::to_string(k));
    else e("add " + R(r) + " = " + R(r) + ", #" + hex(k));
  }
  void scale(int stride) {
    if (stride == 2) e("add R1, R1");
    else if (stride > 2) { imm(2, uint32_t(stride)); e("mr = R1 * R2, uu"); mov(1, 3); }
  }

  // ---- expressions
  bool simple(const EP& x, std::string* operand) {  // right operand usable directly by an ALU instruction
    long long v;
    if (fold16(x, &v)) {
      const uint32_t u = uint32_t(v) & 0xFFFF;
      *operand = u < 64 ? "#" + std::to_string(u) : "#" + hex(u);
      return true;
    }
    if (x->k == Expr::Var) {
      Var* vp = find_var(x->name);
      Var v;
      uint32_t a;
      if (vp) v = *vp;
      else if (implicit_ram(x->name, &a)) { v.kind = Var::Ram; v.addr = a; }
      else return false;
      if (v.t.is_ptr() && v.t.arr >= 0) return false;
      if (v.t.is32()) return false;
      if (v.kind == Var::Frame && v.off >= 0 && v.off < 64) { *operand = "[BP+" + std::to_string(v.off) + "]"; return true; }
      if (v.kind == Var::Ram) { *operand = "[" + hex(v.addr) + "]"; return true; }
      if (v.kind == Var::Folded) { const uint32_t u = uint32_t(v.value) & 0xFFFF; *operand = u < 64 ? "#" + std::to_string(u) : "#" + hex(u); return true; }
    }
    return false;
  }
  void alu(const std::string& op, int r, const std::string& operand) {  // r op= operand
    const bool wide = operand[0] == '#' ? operand.size() > 3 && operand.find("0x") != std::string::npos : operand.find("[0x") == 0;
    if (wide) e(op + " " + R(r) + " = " + R(r) + ", " + operand);
    else e(op + " " + R(r) + ", " + operand);
  }

  void gen(const EP& x) {  // value -> R1 (R1:R2)
    const int line = x->line;
    switch (x->k) {
      case Expr::Num: {
        const Type t = type_of(x);
        imm(1, uint32_t(x->v));
        if (t.is32()) imm(2, uint32_t(x->v >> 16));
        return;
      }
      case Expr::Str: fail(line, "a string only goes into a const array");
      case Expr::Var: {
        Var v = var(*x);
        if (v.kind == Var::Folded) { imm(1, uint32_t(v.value)); if (v.t.is32()) imm(2, uint32_t(v.value >> 16)); return; }
        if (v.t.arr >= 0) {  // array decays to its address
          if (v.kind == Var::Const) fail(line, "const tables can only be indexed");
          addr_of_base(x);
          return;
        }
        if (v.kind == Var::Const) { far_const(v, nullptr); return; }
        LV lv;
        lv.t = v.t;
        if (v.kind == Var::Frame) { lv.k = LV::Frame; lv.off = v.off; }
        else { lv.k = LV::Ram; lv.addr = v.addr; }
        load_lv(lv);
        return;
      }
      case Expr::Cast: {
        const Type from = type_of(x->a[0]), to = x->cast;
        gen(x->a[0]);
        if (to.is32() && !from.is32()) extend(from.sign());
        return;
      }
      case Expr::Index: {
        Type bt = type_of(x->a[0]);
        if (x->a[0]->k == Expr::Var && var(*x->a[0]).kind == Var::Const) { Var v = var(*x->a[0]); far_const(v, &x->a[1]); return; }
        index_addr(x);
        LV lv;
        lv.k = LV::Ptr;
        lv.t = bt.pointee();
        load_lv(lv);
        return;
      }
      case Expr::Un: gen_unary(x); return;
      case Expr::Assign: gen_assign(x); return;
      case Expr::Pre: case Expr::Post: gen_incdec(x); return;
      case Expr::Cond: {
        const std::string f = lab("cf"), d = lab("cd");
        cond_jump(x->a[0], f, false);
        gen_as(x->a[1], type_of(x));
        jmp("jmp", d);
        label(f);
        gen_as(x->a[2], type_of(x));
        label(d);
        return;
      }
      case Expr::Call: gen_call(x); return;
      case Expr::Bin: gen_binary(x); return;
    }
  }
  void gen_as(const EP& x, const Type& t) {  // value converted to t
    gen(x);
    if (t.is32() && !type_of(x).is32()) extend(type_of(x).sign());
  }
  void extend(bool sign) {
    if (sign) { mov(2, 1); for (int k = 0; k < 4; ++k) e("ld R2, R2 asr 4"); }
    else imm(2, 0);
  }
  void far_const(const Var& v, const EP* index) {  // value of a const table element (or scalar) via DS
    const int stride = v.t.arr >= 0 ? v.t.scalar_words() : 1;
    if (index) {
      gen(*index);
      scale(stride);
    } else {
      imm(1, 0);
    }
    e("ld R3 = R3, #{" + v.label + "}");
    e("ld R4 = R4, #{" + v.label + ":hi}");
    e("add R3, R1");
    e("adc R4, #0");
    e("ds = R4");
    if ((v.t.arr >= 0 ? Type{v.t.b} : v.t).is32()) { e("ld R1, D:[R3++]"); e("ld R2, D:[R3]"); }
    else e("ld R1, D:[R3]");
  }

  void gen_unary(const EP& x) {
    const std::string& o = x->op;
    const Type t = type_of(x);
    if (o == "&") {
      const EP& a = x->a[0];
      if (a->k == Expr::Var) {
        Var v = var(*a);
        if (v.kind == Var::Frame) { frame_addr(1, v.off); return; }
        if (v.kind == Var::Ram) { imm(1, v.addr); return; }
        fail(x->line, "no address for '" + a->name + "' (const data lives in code space)");
      }
      if (a->k == Expr::Index) { index_addr(a); return; }
      if (a->k == Expr::Un && a->op == "*") { gen(a->a[0]); return; }
      fail(x->line, "& needs a variable or array element");
    }
    if (o == "*") {
      gen(x->a[0]);
      LV lv;
      lv.k = LV::Ptr;
      lv.t = t;
      load_lv(lv);
      return;
    }
    if (o == "!") { bool_value(x); return; }
    gen(x->a[0]);
    if (o == "+") return;
    if (o == "-") {
      if (t.is32()) { e("xor R1 = R1, #0xFFFF"); e("xor R2 = R2, #0xFFFF"); e("add R1, #1"); e("adc R2, #0"); }
      else e("neg R1, R1");
      return;
    }
    if (o == "~") {
      e("xor R1 = R1, #0xFFFF");
      if (t.is32()) e("xor R2 = R2, #0xFFFF");
    }
  }
  void bool_value(const EP& x) {  // 0 / 1 from a condition
    const std::string f = lab("bf"), d = lab("bd");
    cond_jump(x, f, false);
    imm(1, 1);
    jmp("jmp", d);
    label(f);
    imm(1, 0);
    label(d);
  }

  void gen_binary(const EP& x) {
    const std::string& o = x->op;
    if (o == ",") { gen(x->a[0]); gen(x->a[1]); return; }
    if (o == "&&" || o == "||" || o == "==" || o == "!=" || o == "<" || o == ">" || o == "<=" || o == ">=") { bool_value(x); return; }
    const Type t = type_of(x);
    Type ta = type_of(x->a[0]), tb = type_of(x->a[1]);
    if (ta.arr >= 0) { ta.arr = -1; ++ta.ptr; }
    if (tb.arr >= 0) { tb.arr = -1; ++tb.ptr; }
    // pointer arithmetic
    if ((o == "+" || o == "-") && (ta.is_ptr() || tb.is_ptr())) {
      if (ta.is_ptr() && tb.is_ptr()) {  // difference in elements
        gen(x->a[1]);
        push(1, 1);
        gen(x->a[0]);
        pop(2, 2);
        e("sub R1, R2");
        const int s = ta.stride();
        if (s == 2) e("ld R1, R1 asr 1");
        else if (s > 2) fail(x->line, "pointer difference of large elements");
        return;
      }
      const EP& p = ta.is_ptr() ? x->a[0] : x->a[1];
      const EP& n = ta.is_ptr() ? x->a[1] : x->a[0];
      const int s = (ta.is_ptr() ? ta : tb).stride();
      gen(n);
      scale(s);
      push(1, 1);
      gen(p);
      pop(2, 2);
      e(o == "+" ? "add R1, R2" : "sub R1, R2");
      return;
    }
    if (t.is32()) { gen_binary32(x, t); return; }
    // 16-bit
    std::string operand;
    long long k;
    const bool kconst = fold16(x->a[1], &k);
    if ((o == "+" || o == "-" || o == "&" || o == "|" || o == "^") && simple(x->a[1], &operand)) {
      gen(x->a[0]);
      static const std::map<std::string, std::string> M = {{"+", "add"}, {"-", "sub"}, {"&", "and"}, {"|", "or"}, {"^", "xor"}};
      alu(M.at(o), 1, operand);
      return;
    }
    if ((o == "<<" || o == ">>") && kconst) {
      gen(x->a[0]);
      shift_const(o == "<<" ? "lsl" : (t.sign() ? "asr" : "lsr"), int(k & 0xFFFF));
      return;
    }
    if (o == "*" && kconst && k > 0 && (k & (k - 1)) == 0) {
      gen(x->a[0]);
      int sh = 0;
      while ((1LL << sh) < k) ++sh;
      shift_const("lsl", sh);
      return;
    }
    gen(x->a[1]);
    push(1, 1);
    gen(x->a[0]);
    pop(2, 2);
    if (o == "+") e("add R1, R2");
    else if (o == "-") e("sub R1, R2");
    else if (o == "&") e("and R1, R2");
    else if (o == "|") e("or R1, R2");
    else if (o == "^") e("xor R1, R2");
    else if (o == "*") { e("mr = R1 * R2, uu"); mov(1, 3); }
    else if (o == "<<" || o == ">>") shift_var(o == "<<" ? "lsl" : (t.sign() ? "asr" : "lsr"));
    else if (o == "/" || o == "%") {
      const std::string fn = std::string(t.sign() ? "__s" : "__u") + (o == "/" ? "div" : "mod");
      used_runtime.insert(fn);
      push(2, 2);
      push(1, 1);
      e("call c_" + fn);
      e("add SP, #2");
    } else fail(x->line, "operator " + o + " isn't supported here");
  }
  void shift_const(const std::string& kind, int n) {
    if (n >= 16) {
      if (kind == "asr") { for (int k = 0; k < 4; ++k) e("ld R1, R1 asr 4"); }
      else imm(1, 0);
      return;
    }
    while (n > 0) {
      const int s = std::min(n, 4);
      e("ld R1, R1 " + kind + " " + std::to_string(s));
      n -= s;
    }
  }
  void shift_var(const std::string& kind) {  // R1 <<= R2 (count taken mod 16)
    const std::string lp = lab("sh"), dn = lab("sd");
    e("and R2, #15");
    label(lp);
    e("cmp R2, #0");
    jmp("je", dn);
    e("ld R1, R1 " + kind + " 1");
    e("sub R2, #1");
    jmp("jmp", lp);
    label(dn);
  }
  void gen_binary32(const EP& x, const Type& t) {
    const std::string& o = x->op;
    long long k;
    if ((o == "<<" || o == ">>") && fold16(x->a[1], &k)) {
      gen_as(x->a[0], t);
      shift32(o == "<<" ? 0 : (t.sign() ? 2 : 1), int(k & 63));
      return;
    }
    if (o == "*") {  // 32 x 32 -> low 32 bits (runtime)
      used_runtime.insert("__mul32");
      gen_as(x->a[1], t);
      push(1, 2);
      gen_as(x->a[0], t);
      push(1, 2);
      e("call c___mul32");
      e("add SP, #4");
      return;
    }
    gen_as(x->a[1], t);
    push(1, 2);
    gen_as(x->a[0], t);
    pop(3, 4);
    if (o == "+") { e("add R1, R3"); e("adc R2, R4"); }
    else if (o == "-") { e("sub R1, R3"); e("sbc R2, R4"); }
    else if (o == "&") { e("and R1, R3"); e("and R2, R4"); }
    else if (o == "|") { e("or R1, R3"); e("or R2, R4"); }
    else if (o == "^") { e("xor R1, R3"); e("xor R2, R4"); }
    else fail(x->line, "32-bit " + o + " isn't supported (only + - * & | ^ and shifts by a constant)");
  }
  void shift32(int kind, int n) {  // 0 lsl, 1 lsr, 2 asr; R1:R2
    if (n >= 32) { if (kind == 2) { mov(1, 2); for (int j = 0; j < 4; ++j) e("ld R1, R1 asr 4"); mov(2, 1); } else { imm(1, 0); imm(2, 0); } return; }
    if (n >= 16) {
      if (kind == 0) { mov(2, 1); imm(1, 0); for (int j = 16; j < n; ++j) e("ld R2, R2 lsl 1"); }
      else { mov(1, 2); if (kind == 2) { for (int j = 0; j < 4; ++j) e("ld R2, R2 asr 4"); } else imm(2, 0); for (int j = 16; j < n; ++j) e(std::string("ld R1, R1 ") + (kind == 2 ? "asr" : "lsr") + " 1"); }
      return;
    }
    for (int j = 0; j < n; ++j) {
      if (kind == 0) { e("add R1, R1"); e("adc R2, R2"); }
      else {
        mov(3, 2);
        for (int s = 0; s < 3; ++s) e("ld R3, R3 lsl 4");
        e("ld R3, R3 lsl 3");  // bit 0 of the high word -> bit 15
        e("ld R1, R1 lsr 1");
        e("or R1, R3");
        e(std::string("ld R2, R2 ") + (kind == 2 ? "asr" : "lsr") + " 1");
      }
    }
  }

  // condition -> jump to `target` when cond == when
  void cond_jump(const EP& x, const std::string& target, bool when) {
    if (x->k == Expr::Un && x->op == "!") { cond_jump(x->a[0], target, !when); return; }
    if (x->k == Expr::Bin && (x->op == "&&" || x->op == "||")) {
      const bool is_and = x->op == "&&";
      if (is_and != when) {  // (a && b) false -> either false; (a || b) true -> either true
        cond_jump(x->a[0], target, when);
        cond_jump(x->a[1], target, when);
      } else {
        const std::string skip = lab("cs");
        cond_jump(x->a[0], skip, !when);
        cond_jump(x->a[1], target, when);
        label(skip);
      }
      return;
    }
    static const std::set<std::string> rel = {"==", "!=", "<", ">", "<=", ">="};
    if (x->k == Expr::Bin && rel.count(x->op)) {
      Type ta = type_of(x->a[0]), tb = type_of(x->a[1]);
      const Type ct = arith(ta.arr >= 0 ? Type{1} : ta, tb.arr >= 0 ? Type{1} : tb);
      const bool sgn = ct.sign() && !ta.is_ptr() && !tb.is_ptr();
      std::string j = x->op == "==" ? "je" : x->op == "!=" ? "jne"
                      : x->op == "<" ? (sgn ? "jss" : "jcc") : x->op == ">=" ? (sgn ? "jsc" : "jcs")
                      : x->op == "<=" ? (sgn ? "jle" : "jbe") : (sgn ? "jg" : "ja");
      if (!when) j = inverse(j);
      if (ct.is32()) { cond32(x, j, target, sgn); return; }
      std::string operand;
      if (simple(x->a[1], &operand)) {
        gen(x->a[0]);
        alu("cmp", 1, operand);
      } else {
        gen(x->a[1]);
        push(1, 1);
        gen(x->a[0]);
        pop(2, 2);
        e("cmp R1, R2");
      }
      jmp(j, target);
      return;
    }
    long long v;
    if (fold16(x, &v)) {
      if ((v != 0) == when) jmp("jmp", target);
      return;
    }
    gen(x);
    if (type_of(x).is32()) e("or R1, R2");
    else e("cmp R1, #0");
    jmp(when ? "jne" : "je", target);
  }
  void cond32(const EP& x, const std::string& j, const std::string& target, bool sgn) {
    const Type t = sgn ? Type{4} : Type{3};
    gen_as(x->a[1], t);
    push(1, 2);
    gen_as(x->a[0], t);
    pop(3, 4);
    if (j == "je" || j == "jne") {
      e("xor R1, R3");
      e("xor R2, R4");
      e("or R1, R2");
      jmp(j, target);
      return;
    }
    // high words decide unless equal; then the low words, unsigned
    static const std::map<std::string, std::string> lo = {{"jss", "jcc"}, {"jsc", "jcs"}, {"jle", "jbe"}, {"jg", "ja"},
                                                          {"jcc", "jcc"}, {"jcs", "jcs"}, {"jbe", "jbe"}, {"ja", "ja"}};
    static const std::map<std::string, std::string> strict = {{"jss", "jss"}, {"jsc", "jg"}, {"jle", "jss"}, {"jg", "jg"},
                                                              {"jcc", "jcc"}, {"jcs", "ja"}, {"jbe", "jcc"}, {"ja", "ja"}};
    // strict: the high-word comparison that alone makes the relation true; the reverse makes it false
    static const std::map<std::string, std::string> rev = {{"jss", "jg"}, {"jsc", "jss"}, {"jle", "jg"}, {"jg", "jss"},
                                                           {"jcc", "ja"}, {"jcs", "jcc"}, {"jbe", "ja"}, {"ja", "jcc"}};
    const std::string no = lab("c32");
    e("cmp R2, R4");
    jmp(strict.at(j), target);
    jmp(rev.at(j), no);
    e("cmp R1, R3");
    jmp(lo.at(j), target);
    label(no);
  }

  void gen_assign(const EP& x) {
    const std::string& o = x->op;
    const EP& lhs = x->a[0];
    const Type lt = type_of(lhs);
    if (o == "=") {
      gen_as(x->a[1], lt);
      if (lhs->k == Expr::Var) { store_lv(lvalue(lhs)); return; }
      // value first, then the address (may need registers)
      if (lt.is32()) push(1, 2); else push(1, 1);
      LV lv = lvalue(lhs);  // address -> R1
      mov(3, 1);
      if (lt.is32()) pop(1, 2); else pop(1, 1);
      store_lv(lv, 3);
      return;
    }
    // compound: lhs = lhs op rhs
    auto bin = std::make_shared<Expr>();
    bin->k = Expr::Bin;
    bin->op = o.substr(0, o.size() - 1);
    bin->line = x->line;
    if (lhs->k == Expr::Var) {
      bin->a = {lhs, x->a[1]};
      auto as = std::make_shared<Expr>(*x);
      as->op = "=";
      as->a = {lhs, std::make_shared<Expr>(Expr{Expr::Cast, "", "", 0, {bin}, lt, x->line})};
      gen_assign(as);
      return;
    }
    // address once: p = &lhs; *p = *p op rhs  (the address lives on the stack meanwhile)
    LV lv = lvalue(lhs);  // address in R1
    push(1, 1);
    LV cur;
    cur.k = LV::Ptr;
    cur.t = lt;
    load_lv(cur);  // R1 = *addr
    // rhs evaluation must not disturb the value: keep the old value on the stack too
    if (lt.is32()) push(1, 2); else push(1, 1);
    // evaluate rhs, then combine with the saved value
    gen_as(x->a[1], lt);
    if (lt.is32()) { mov(3, 1); mov(4, 2); pop(1, 2); }
    else { mov(2, 1); pop(1, 1); }
    combine(bin->op, lt, x->line);
    pop(3, 3);
    store_lv(lv, 3);
  }
  void combine(const std::string& o, const Type& t, int line) {  // R1 = R1 op R2 (32-bit: R1:R2 op R3:R4)
    if (t.is32()) {
      if (o == "+") { e("add R1, R3"); e("adc R2, R4"); }
      else if (o == "-") { e("sub R1, R3"); e("sbc R2, R4"); }
      else if (o == "&") { e("and R1, R3"); e("and R2, R4"); }
      else if (o == "|") { e("or R1, R3"); e("or R2, R4"); }
      else if (o == "^") { e("xor R1, R3"); e("xor R2, R4"); }
      else fail(line, "32-bit " + o + "= isn't supported");
      return;
    }
    if (t.is_ptr() && (o == "+" || o == "-")) {
      const int s = t.stride();
      if (s > 1) { push(1, 1); mov(1, 2); scale(s); mov(2, 1); pop(1, 1); }
    }
    if (o == "+") e("add R1, R2");
    else if (o == "-") e("sub R1, R2");
    else if (o == "&") e("and R1, R2");
    else if (o == "|") e("or R1, R2");
    else if (o == "^") e("xor R1, R2");
    else if (o == "*") { e("mr = R1 * R2, uu"); mov(1, 3); }
    else if (o == "<<" || o == ">>") shift_var(o == "<<" ? "lsl" : (t.sign() ? "asr" : "lsr"));
    else if (o == "/" || o == "%") {
      const std::string fn = std::string(t.sign() ? "__s" : "__u") + (o == "/" ? "div" : "mod");
      used_runtime.insert(fn);
      push(2, 2);
      push(1, 1);
      e("call c_" + fn);
      e("add SP, #2");
    } else fail(line, o + "= isn't supported");
  }
  void gen_incdec(const EP& x) {
    const EP& v = x->a[0];
    const Type t = type_of(v);
    const long long step = (t.is_ptr() ? t.stride() : 1) * (x->op == "++" ? 1 : -1);
    auto one = std::make_shared<Expr>();
    one->k = Expr::Num;
    one->v = t.is_ptr() ? (x->op == "++" ? 1 : -1) : (x->op == "++" ? 1 : -1);
    one->line = x->line;
    auto as = std::make_shared<Expr>();
    as->k = Expr::Assign;
    as->op = "+=";
    as->a = {v, one};
    as->line = x->line;
    gen_assign(as);
    if (x->k == Expr::Post) {  // the old value: new - step (modulo arithmetic)
      if (t.is32()) { e("sub R1 = R1, #" + hex(uint32_t(step) & 0xFFFF)); e("sbc R2 = R2, #" + hex(uint32_t(step >> 16) & 0xFFFF)); }
      else e("sub R1 = R1, #" + hex(uint32_t(step) & 0xFFFF));
    }
  }

  void gen_call(const EP& x) {
    const std::string& n = x->name;
    if (n == "__sizeof") {
      const EP& a = x->a[0];
      int w = type_of(a).words();
      if (a->k == Expr::Var) w = var(*a).t.words();
      imm(1, uint32_t(w));
      return;
    }
    if (n == "far_addr") {  // the 22-bit word address of a const table (for far_read, DMA, video registers)
      if (x->a.size() != 1 || x->a[0]->k != Expr::Var || var(*x->a[0]).kind != Var::Const)
        fail(x->line, "far_addr(const_table)");
      const Var v = var(*x->a[0]);
      e("ld R1 = R1, #{" + v.label + "}");
      e("ld R2 = R2, #{" + v.label + ":hi}");
      return;
    }
    if (n == "far_read") {
      if (x->a.size() != 1) fail(x->line, "far_read(address)");
      Type l;
      l.b = 3;
      gen_as(x->a[0], l);
      e("ds = R2");
      e("ld R1, D:[R1]");
      return;
    }
    if (n == "far_write") {
      if (x->a.size() != 2) fail(x->line, "far_write(address, value)");
      gen(x->a[1]);
      push(1, 1);
      Type l;
      l.b = 3;
      gen_as(x->a[0], l);
      pop(3, 3);
      e("ds = R2");
      e("st R3, D:[R1]");
      return;
    }
    if (n == "__mulu") {  // u16 * u16 -> u32
      gen(x->a[1]);
      push(1, 1);
      gen(x->a[0]);
      pop(2, 2);
      e("mr = R1 * R2, uu");
      mov(1, 3);
      mov(2, 4);
      return;
    }
    const std::string target = call_target(n, x->line);
    auto f = fns.find(n);
    const FnSig* sig = (f != fns.end() && f->second.known) ? &f->second : nullptr;
    if (sig && sig->unchecked) sig = nullptr;  // f() prototype: return type only
    if (sig && sig->params.size() != x->a.size()) fail(x->line, n + " takes " + std::to_string(sig->params.size()) + " argument(s)");
    int words = 0;
    for (size_t i = x->a.size(); i-- > 0;) {
      Type pt = sig ? sig->params[i] : type_of(x->a[i]);
      if (pt.arr >= 0) { pt.arr = -1; ++pt.ptr; }
      gen_as(x->a[i], pt);
      if (pt.is32()) { push(1, 2); words += 2; }
      else { push(1, 1); words += 1; }
    }
    e("call " + target);
    if (words) {
      if (words < 64) e("add SP, #" + std::to_string(words));
      else e("add SP = SP, #" + hex(uint32_t(words)));
    }
  }

  // ---- statements
  void alloc(const SP& s) {  // frame slots for every declaration (no reuse)
    if (!s) return;
    if (s->k == Stmt::Decl) { s->slot = nloc; nloc += std::max(1, s->t.words()); }
    for (auto& b : s->body) alloc(b);
    alloc(s->s1);
    alloc(s->s2);
  }
  void stmt(const SP& s) {
    if (!s) return;
    switch (s->k) {
      case Stmt::Empty: return;
      case Stmt::ExprS: gen(s->e); return;
      case Stmt::Block: {
        const bool scope = s->name != "decls";
        if (scope) scopes.emplace_back();
        for (auto& b : s->body) stmt(b);
        if (scope) scopes.pop_back();
        return;
      }
      case Stmt::Decl: {
        Var v;
        v.t = s->t;
        v.kind = Var::Frame;
        v.off = s->slot;
        if (v.t.cst && s->e && v.t.arr < 0) {
          long long k;
          if (fold16(s->e, &k)) { v.kind = Var::Folded; v.value = k; scopes.back()[s->name] = v; return; }  // (ring ops only)
        }
        scopes.back()[s->name] = v;
        if (s->e) {
          if (v.t.arr >= 0) fail(s->line, "initialize arrays with { ... }");
          gen_as(s->e, v.t);
          LV lv;
          lv.k = LV::Frame;
          lv.off = v.off;
          lv.t = v.t;
          store_lv(lv);
        }
        for (size_t i = 0; i < s->init.size(); ++i) {
          if (v.t.arr < 0 || int(i) >= v.t.arr) fail(s->line, "too many initializers");
          Type et = v.t.pointee();
          gen_as(s->init[i], et);
          LV lv;
          lv.k = LV::Frame;
          lv.off = v.off + int(i) * et.words();
          lv.t = et;
          store_lv(lv);
        }
        return;
      }
      case Stmt::If: {
        const std::string f = lab("else"), d = lab("fi");
        cond_jump(s->e, f, false);
        stmt(s->s1);
        if (s->s2) { jmp("jmp", d); label(f); stmt(s->s2); label(d); }
        else label(f);
        return;
      }
      case Stmt::While: {
        const std::string top = lab("wh"), end = lab("we");
        label(top);
        cond_jump(s->e, end, false);
        brk.push_back(end);
        cont.push_back(top);
        stmt(s->s1);
        brk.pop_back();
        cont.pop_back();
        jmp("jmp", top);
        label(end);
        return;
      }
      case Stmt::Do: {
        const std::string top = lab("do"), c = lab("dc"), end = lab("de");
        label(top);
        brk.push_back(end);
        cont.push_back(c);
        stmt(s->s1);
        brk.pop_back();
        cont.pop_back();
        label(c);
        cond_jump(s->e, top, true);
        label(end);
        return;
      }
      case Stmt::For: {
        scopes.emplace_back();
        if (s->s2) stmt(s->s2);
        if (s->e) gen(s->e);
        const std::string top = lab("fo"), c = lab("fc"), end = lab("fe");
        label(top);
        if (s->e2) cond_jump(s->e2, end, false);
        brk.push_back(end);
        cont.push_back(c);
        stmt(s->s1);
        brk.pop_back();
        cont.pop_back();
        label(c);
        if (s->e3) gen(s->e3);
        jmp("jmp", top);
        label(end);
        scopes.pop_back();
        return;
      }
      case Stmt::Switch: {
        const std::string end = lab("se");
        gen(s->e);
        std::vector<std::pair<long long, std::string>> cases;
        std::string def;
        // collect case labels in the body (top level of the switch block)
        std::function<void(const SP&)> collect = [&](const SP& b) {
          if (!b) return;
          if (b->k == Stmt::Case) { b->name = lab("case"); cases.push_back({b->v, b->name}); }
          if (b->k == Stmt::Default) { b->name = lab("def"); def = b->name; }
          if (b->k == Stmt::Block) for (auto& c : b->body) collect(c);
        };
        collect(s->s1);
        for (auto& [v, l] : cases) {
          const uint32_t u = uint32_t(v) & 0xFFFF;
          if (u < 64) e("cmp R1, #" + std::to_string(u));
          else e("cmp R1 = R1, #" + hex(u));
          jmp("je", l);
        }
        jmp("jmp", def.empty() ? end : def);
        brk.push_back(end);
        stmt(s->s1);
        brk.pop_back();
        label(end);
        return;
      }
      case Stmt::Case: case Stmt::Default: label(s->name); return;
      case Stmt::Ret:
        if (s->e) {
          if (fn_ret.is_void()) fail(s->line, "return with a value in a void function");
          gen_as(s->e, fn_ret);
        }
        jmp("jmp", ret_label);
        return;
      case Stmt::Brk:
        if (brk.empty()) fail(s->line, "break outside a loop or switch");
        jmp("jmp", brk.back());
        return;
      case Stmt::Cont:
        if (cont.empty()) fail(s->line, "continue outside a loop");
        jmp("jmp", cont.back());
        return;
      case Stmt::Goto: jmp("jmp", fn_label + "__u_" + s->name); return;
      case Stmt::Label: label(fn_label + "__u_" + s->name); return;
      case Stmt::Asm: {
        std::istringstream in(s->name);
        std::string l;
        while (std::getline(in, l)) if (!l.empty()) e(l);
        return;
      }
    }
  }

  void function(const FuncDef& f) {
    fn_label = fns[f.name].label;
    ret_label = fn_label + "__ret";
    fn_ret = f.ret;
    nloc = 0;
    nlab = 0;
    alloc(f.body);
    scopes.clear();
    scopes.emplace_back();
    int pw = 0;
    for (const auto& p : f.params) {
      Var v;
      v.t = p.t;
      v.kind = Var::Frame;
      v.off = nloc + 3 + pw;
      pw += std::max(1, p.t.words());
      if (!p.name.empty()) scopes.back()[p.name] = v;
    }
    label(fn_label);
    e("push BP-BP to [SP]");
    if (nloc) {
      if (nloc < 64) e("sub SP, #" + std::to_string(nloc));
      else e("sub SP = SP, #" + hex(uint32_t(nloc)));
    }
    e("add BP = SP, #0x0001");
    stmt(f.body);
    label(ret_label);
    if (nloc) {
      if (nloc < 64) e("add SP, #" + std::to_string(nloc));
      else e("add SP = SP, #" + hex(uint32_t(nloc)));
    }
    e("pop BP-PC from [SP]");
  }
};

// Runtime routines (compiled with a unit that needs them).
const char* kRuntime = R"(
u16 __udiv(u16 a, u16 b) { u16 q = 0, r = 0, i; for (i = 0; i < 16; i++) { r = (r << 1) | (a >> 15); a = a << 1; q = q << 1; if (r >= b) { r = r - b; q = q | 1; } } return q; }
u16 __umod(u16 a, u16 b) { u16 r = 0, i; for (i = 0; i < 16; i++) { r = (r << 1) | (a >> 15); a = a << 1; if (r >= b) r = r - b; } return r; }
s16 __sdiv(s16 a, s16 b) { u16 ua = a < 0 ? -a : a, ub = b < 0 ? -b : b; u16 q = __udiv(ua, ub); if ((a < 0) != (b < 0)) return -q; return q; }
s16 __smod(s16 a, s16 b) { u16 ua = a < 0 ? -a : a, ub = b < 0 ? -b : b; u16 r = __umod(ua, ub); if (a < 0) return -r; return r; }
u32 __mul32(u32 a, u32 b) { u32 p = __mulu((u16)a, (u16)b); u16 hi = (u16)(p >> 16) + (u16)a * (u16)(b >> 16) + (u16)(a >> 16) * (u16)b; return (p & 0xFFFF) | ((u32)hi << 16); }
)";

// Branch relaxation: "@J cond label" -> short branch (1 word) or inverted branch over goto (3 words).
std::vector<std::string> relax(const std::vector<std::string>& in, std::vector<std::string>* errors) {
  std::vector<int> size(in.size(), 0);
  std::vector<bool> lng(in.size(), false);
  for (size_t i = 0; i < in.size(); ++i) {
    const std::string& l = in[i];
    if (l.rfind("@J ", 0) == 0) size[i] = 1;
    else if (!l.empty() && l.back() == ':') size[i] = 0;
    else {
      std::string t = l;
      t.erase(0, t.find_first_not_of(' '));
      if (t.rfind(".dw", 0) == 0) size[i] = int(std::count(t.begin(), t.end(), ',')) + 1;
      else if (t.rfind(".text", 0) == 0) size[i] = int(t.size()) - int(t.find('"')) - 2 + 1;
      else {
        size[i] = int(unsp::size_of(t));
        if (!size[i]) errors->push_back("internal: cannot encode \"" + t + "\"");
      }
    }
  }
  for (bool changed = true; changed;) {
    changed = false;
    std::map<std::string, int> addr;
    int a = 0;
    for (size_t i = 0; i < in.size(); ++i) {
      if (!in[i].empty() && in[i].back() == ':' && in[i][0] != ' ') addr[in[i].substr(0, in[i].size() - 1)] = a;
      a += size[i];
    }
    a = 0;
    for (size_t i = 0; i < in.size(); ++i) {
      if (in[i].rfind("@J ", 0) == 0 && !lng[i]) {
        const std::string tgt = in[i].substr(in[i].find(' ', 3) + 1);
        auto it = addr.find(tgt);
        const int d = it == addr.end() ? 1000 : it->second - (a + 1);
        if (d < -63 || d > 63) { lng[i] = true; size[i] = in[i].compare(3, 3, "jmp") == 0 ? 2 : 3; changed = true; }
      }
      a += size[i];
    }
  }
  std::vector<std::string> out;
  int k = 0;
  for (size_t i = 0; i < in.size(); ++i) {
    const std::string& l = in[i];
    if (l.rfind("@J ", 0) != 0) { out.push_back(l); continue; }
    const size_t sp = l.find(' ', 3);
    const std::string c = l.substr(3, sp - 3), tgt = l.substr(sp + 1);
    if (!lng[i]) { out.push_back("    " + c + " " + tgt); continue; }
    if (c == "jmp") { out.push_back("    goto " + tgt); continue; }
    const std::string skip = "__rx" + std::to_string(k++) + "_" + tgt;
    out.push_back("    " + inverse(c) + " " + skip);
    out.push_back("    goto " + tgt);
    out.push_back(skip + ":");
  }
  return out;
}

Unit compile_once(const std::string& source, const Env& env, std::set<std::string>* runtime_used) {
  Unit u;
  Gen g(env, u);
  try {
    Parser ps;
    ps.t = lex(source);
    ps.program();
    // signatures
    for (const auto& f : ps.funcs) {
      FnSig& s = g.fns[f.name];
      s.ret = f.ret;
      s.params.clear();
      for (const auto& p : f.params) s.params.push_back(p.t);
      s.label = "c_" + f.name;
      s.known = true;
      s.defined = s.defined || f.body != nullptr;
      s.unchecked = !s.defined && f.params.empty();
    }
    // globals
    for (const auto& gd : ps.globals) {
      Var v;
      v.t = gd.t;
      if (gd.at) {
        v.kind = Var::Ram;
        v.addr = gd.addr;
      } else if (gd.t.cst) {
        if (gd.t.arr < 0 && gd.init.size() == 1) {
          long long k;
          if (!Parser::fold(gd.init[0], &k)) fail(gd.line, "a const value needs a constant");
          v.kind = Var::Folded;
          v.value = k;
        } else {
          v.kind = Var::Const;
          v.label = "k_" + gd.name;
          g.data.push_back(v.label + ":");
          if (gd.has_str) {
            g.data.push_back("    .text \"" + gd.str + "\"");
          } else {
            std::string line;
            for (size_t i = 0; i < gd.init.size(); ++i) {
              long long k;
              if (!Parser::fold(gd.init[i], &k)) fail(gd.line, "const table values must be constants");
              const Type et = gd.t.arr >= 0 ? Type{gd.t.b} : gd.t;
              std::vector<uint32_t> ws = {uint32_t(k) & 0xFFFF};
              if (et.is32()) ws.push_back(uint32_t(k >> 16) & 0xFFFF);
              for (uint32_t w : ws) line += (line.empty() ? "" : ", ") + Gen::hex(w);
            }
            const int pad = gd.t.words() - int(gd.init.size()) * (gd.t.arr >= 0 ? gd.t.scalar_words() : gd.t.words());
            for (int i = 0; i < pad; ++i) line += (line.empty() ? "" : ", ") + std::string("0x0000");
            if (!line.empty()) g.data.push_back("    .dw " + line);
          }
        }
      } else {
        if (!gd.init.empty() || gd.has_str) fail(gd.line, "RAM variables can't have initial values (they start as what's in RAM; set them in code), or make it const");
        v.kind = Var::Ram;
        v.addr = g.ram_next;
        g.ram_next += uint32_t(std::max(1, gd.t.words()));
        if (g.ram_next > env.ram_hi) fail(gd.line, "out of RAM for C variables (" + Gen::hex(env.ram_lo) + "-" + Gen::hex(env.ram_hi - 1) + ")");
        u.globals[gd.name] = v.addr;
      }
      g.globals[gd.name] = v;
    }
    u.ram_used = g.ram_next - env.ram_lo;
    for (const auto& f : ps.funcs) {
      if (!f.body) continue;
      g.function(f);
      Function fn;
      fn.name = f.name;
      fn.label = "c_" + f.name;
      fn.line = f.line;
      for (const auto& p : f.params) fn.params += std::max(1, p.t.words());
      if (f.name.size() == 8 && f.name.rfind("F_", 0) == 0) {
        char* e;
        const unsigned long a = std::strtoul(f.name.c_str() + 2, &e, 16);
        if (!*e) { fn.replaces = true; fn.replace_addr = uint32_t(a); }
      } else if (env.labels.count(f.name)) {
        fn.replaces = true;
        fn.replace_addr = env.labels.at(f.name);
      }
      fn.hook = f.hook;
      fn.hook_addr = f.hook_addr;
      u.functions.push_back(fn);
    }
    if (runtime_used) *runtime_used = g.used_runtime;
  } catch (const CompileError& e) {
    u.errors.push_back("line " + std::to_string(e.line) + ": " + e.msg);
    return u;
  }
  std::vector<std::string> errs;
  const auto lines = relax(g.L, &errs);
  for (auto& e : errs) u.errors.push_back(e);
  std::string s;
  for (const auto& l : lines) s += l + "\n";
  for (const auto& l : g.data) s += l + "\n";
  u.asm_text = s;
  return u;
}

}  // namespace

Unit compile(const std::string& source, const Env& env) {
  std::set<std::string> rt;
  Unit u = compile_once(source, env, &rt);
  if (!u.ok() || rt.empty()) return u;
  // the unit uses runtime routines: compile them with it (they may use each other)
  Unit full = compile_once(source + "\n" + kRuntime, env, nullptr);
  if (!full.ok()) return full;
  // drop the runtime functions from the user's list
  std::vector<Function> fs;
  for (auto& f : full.functions)
    if (f.name.rfind("__", 0) != 0) fs.push_back(f);
  full.functions = fs;
  return full;
}

}  // namespace furby::fcc
