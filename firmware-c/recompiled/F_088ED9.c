// F_088ED9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_088EB8();
u32 F_088F0F();
u32 F_088FB2();
void F_088ED9(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, t1;
    s32 _rv;
    _rv = F_088EB8(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t1 = arg_1;
    g_54EF = arg_0;
    g_54F0 = t1;
    _rv = F_088FB2(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_54F1 = 1;
    _rv = F_088F0F(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
