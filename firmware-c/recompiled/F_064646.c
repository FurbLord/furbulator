// F_064646 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_064632();
void F_06D8AC();
u32 F_064646(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    g_5406 = (u16)(g_5406 ^ 1);
    _rv = F_064632(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    F_06D8AC(s_2, s_1);
    if (g_5406 == 0) goto L_064667;
    R1 = 0xDB70;
    R2 = 0x64;
    return ((u32)R2 << 16) | R1;
L_064667:
    R1 = 0xA170;
    R2 = 0x65;
    return ((u32)R2 << 16) | R1;
}
