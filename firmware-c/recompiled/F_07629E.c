// F_07629E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07629E(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_0762AD;
    s_2 = 0xCFB;
    s_1 = 0x60;
    goto L_0762D7;
L_0762AD:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_0762B8;
    s_2 = 0x4793;
    s_1 = 0x60;
    goto L_0762D7;
L_0762B8:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_0762C3;
    s_2 = 0xBCC3;
    s_1 = 0x60;
    goto L_0762D7;
L_0762C3:
    if ((s16)arg_0 <= (s16)0xFFF) goto L_0762CE;
    s_2 = 0x822B;
    s_1 = 0x60;
    goto L_0762D7;
L_0762CE:
    if (((s32)(s16)(arg_0) < 0)) goto L_0762D7;
    s_2 = 0xF75B;
    s_1 = 0x60;
L_0762D7:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
