// F_0629E4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0629E4(u16 arg_0)
{
    u16 s_1, s_2, s_3, t2;
    if (((s32)(s16)((u16)(arg_0 + g_5080)) < 0)) goto L_062A00;
    t2 = (u16)(arg_0 + g_5080);
    s_3 = (u16)(arg_0 + g_5080);
    s_2 = 0x64;
    if ((s16)t2 <= (s16)0x64) goto L_0629FD;
    s_1 = s_2;
    goto L_0629FF;
L_0629FD:
    s_1 = s_3;
L_0629FF:
    goto L_062A02;
L_062A00:
    s_1 = 0;
L_062A02:
    g_5080 = s_1;
    return;
}
