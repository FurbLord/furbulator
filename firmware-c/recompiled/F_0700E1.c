// F_0700E1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_070873();
void F_07095A();
u32 F_0709F1();
void F_070A3B();
void F_0700E1(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, t5;
    s32 _rv;
    s_2 = 1;
    s_1 = 0;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0;
    s_1 = 0;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = g_5A56;
    F_070A3B(s_1);
    s_1 = 0x90;
    F_070873(s_1);
    s_1 = g_5A56;
    F_070A3B(s_1);
    s_3 = 2;
    t5 = arg_1;
    s_2 = arg_0;
    s_1 = t5;
    F_07095A(s_3, s_2, s_1);
    s_2 = 0;
    s_1 = 1;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = g_5A57;
    F_070A3B(s_1);
    return;
}
