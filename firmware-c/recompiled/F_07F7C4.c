// F_07F7C4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07F756();
u32 F_07F7C4(void)
{
    u16 R1, R2;
    s32 _rv;
    _rv = F_07F756(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 == 0) goto L_07F7CD;
    R1 = 1;
    return ((u32)R2 << 16) | R1;
L_07F7CD:
    R1 = 0;
    return ((u32)R2 << 16) | R1;
}
