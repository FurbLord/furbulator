// F_05D200 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05D200(void)
{
    u16 R1, R2, s_1;
    s_1 = 0;
L_05D206:
    if ((s16)s_1 > (s16)7) goto L_05D21A;
    far_write((s32)0x538D + (s32)(s16)(s_1), 0);
    s_1 = (u16)(s_1 + 1);
    R1 = 0x538D;
    R2 = 0;
    goto L_05D206;
L_05D21A:
    g_538C = 0;
    return;
}
