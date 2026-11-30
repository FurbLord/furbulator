// F_06A5CB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06A5CB(void)
{
    u16 R1, R2, s_1;
    s_1 = 0;
    g_535C = 0;
    g_531C = 0;
    g_534D = 0;
    s_1 = 0;
L_06A5E2:
    if ((s16)s_1 > (s16)6) goto L_06A603;
    far_write((s32)0x5363 + (s32)(s16)(s_1), 0);
    far_write((s32)0x533D + (s32)(s16)(s_1), 0);
    s_1 = (u16)(s_1 + 1);
    R1 = 0x533D;
    R2 = 0;
    goto L_06A5E2;
L_06A603:
    g_4F99 = 0;
    g_5324 = 0;
    g_531D = 0;
    g_531F = 0;
    g_5320 = 0xFF;
    g_5321 = 0;
    g_5322 = 0;
    g_5357 = 0;
    g_5358 = 0;
    return;
}
