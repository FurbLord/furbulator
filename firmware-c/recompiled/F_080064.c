// F_080064 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_080064(u16 arg_0)
{
    u16 s_1, s_2, s_3, t2;
    if (((s32)(s16)((u16)(arg_0 + g_5083)) < 0)) goto L_080080;
    t2 = (u16)(arg_0 + g_5083);
    s_3 = (u16)(arg_0 + g_5083);
    s_2 = 0x64;
    if ((s16)t2 <= (s16)0x64) goto L_08007D;
    s_1 = s_2;
    goto L_08007F;
L_08007D:
    s_1 = s_3;
L_08007F:
    goto L_080082;
L_080080:
    s_1 = 0;
L_080082:
    g_5083 = s_1;
    return;
}
