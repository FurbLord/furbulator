// F_076756 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
void F_076756(u16 arg_0)
{
    u16 R1, R2, s_1;
    s32 _rv;
    if (arg_0 != 0) goto L_076765;
    s_1 = 0xB;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07676D;
L_076765:
    s_1 = 0xA;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07676D:
    return;
}
