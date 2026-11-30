// F_080089 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_080089(u16 arg_0)
{
    u16 s_1, s_2, s_3, t2;
    if (((s32)(s16)((u16)(arg_0 + g_5084)) < 0)) goto L_0800A5;
    t2 = (u16)(arg_0 + g_5084);
    s_3 = (u16)(arg_0 + g_5084);
    s_2 = 0x64;
    if ((s16)t2 <= (s16)0x64) goto L_0800A2;
    s_1 = s_2;
    goto L_0800A4;
L_0800A2:
    s_1 = s_3;
L_0800A4:
    goto L_0800A7;
L_0800A5:
    s_1 = 0;
L_0800A7:
    g_5084 = s_1;
    return;
}
