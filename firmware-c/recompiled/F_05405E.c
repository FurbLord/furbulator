// F_05405E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0540BE();
void F_07DC2B();
void F_07DC2F();
u32 F_05405E(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t1, t4;
    s32 _rv;
    s_1 = 0xFFFF;
    F_07DC2B();
    t1 = arg_1;
    s_7 = arg_0;
    s_6 = t1;
    s_5 = arg_2;
    t4 = arg_4;
    s_4 = arg_3;
    s_3 = t4;
    s_2 = 1;
    _rv = F_0540BE(s_7, s_6, s_5, s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_07DC2F();
    R1 = s_1;
    return ((u32)R2 << 16) | R1;
}
