// F_079171 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_079171(void)
{
    u16 R1, R2, s_1;
    s_1 = 0;
L_079177:
    if ((s16)s_1 > (s16)0xF) goto L_079198;
    far_write((s32)0x58EB + (s32)(s16)(s_1), 0xFFFF);
    far_write((s32)0x58FB + (s32)(s16)(s_1), 0xFFFF);
    s_1 = (u16)(s_1 + 1);
    R1 = 0x58FB;
    R2 = 0;
    goto L_079177;
L_079198:
    s_1 = 0;
L_07919A:
    if ((s16)s_1 > (s16)0xFF) goto L_0791AD;
    far_write((s32)0x7300 + (s32)(s16)(s_1), 0);
    s_1 = (u16)(s_1 + 1);
    R2 = 0;
    goto L_07919A;
L_0791AD:
    return;
}
