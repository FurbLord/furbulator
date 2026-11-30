// F_091C93 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0901D2();
void F_090624();
void F_090628();
u16 F_091DFE();
u32 F_091C93(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    F_090624();
    s_2 = arg_0;
    _rv = F_0901D2(s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_090628();
    if (s_1 == 0) goto L_091CB1;
    s_2 = s_1;
    R1 = F_091DFE(s_2);
    R1 = 0xFFFF;
    return ((u32)R2 << 16) | R1;
L_091CB1:
    R1 = 0;
    return ((u32)R2 << 16) | R1;
}
