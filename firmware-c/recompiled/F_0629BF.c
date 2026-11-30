// F_0629BF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0629BF(u16 arg_0)
{
    u16 s_1, s_2, s_3, t2;
    if (((s32)(s16)((u16)(arg_0 + g_5081)) < 0)) goto L_0629DB;
    t2 = (u16)(arg_0 + g_5081);
    s_3 = (u16)(arg_0 + g_5081);
    s_2 = 0x64;
    if ((s16)t2 <= (s16)0x64) goto L_0629D8;
    s_1 = s_2;
    goto L_0629DA;
L_0629D8:
    s_1 = s_3;
L_0629DA:
    goto L_0629DD;
L_0629DB:
    s_1 = 0;
L_0629DD:
    g_5081 = s_1;
    return;
}
