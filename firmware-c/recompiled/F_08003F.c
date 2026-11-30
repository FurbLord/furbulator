// F_08003F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08003F(u16 arg_0)
{
    u16 s_1, s_2, s_3, t2;
    if (((s32)(s16)((u16)(arg_0 + g_5082)) < 0)) goto L_08005B;
    t2 = (u16)(arg_0 + g_5082);
    s_3 = (u16)(arg_0 + g_5082);
    s_2 = 0x64;
    if ((s16)t2 <= (s16)0x64) goto L_080058;
    s_1 = s_2;
    goto L_08005A;
L_080058:
    s_1 = s_3;
L_08005A:
    goto L_08005D;
L_08005B:
    s_1 = 0;
L_08005D:
    g_5082 = s_1;
    return;
}
