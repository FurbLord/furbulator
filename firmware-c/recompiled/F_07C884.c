// F_07C884 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06F99C();
u32 F_08659E();
void F_08B728();
void F_07C884(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_1 = arg_0;
    _rv = F_08659E(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    _rv = F_06F99C(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = arg_0;
    F_08B728(s_1);
    return;
}
