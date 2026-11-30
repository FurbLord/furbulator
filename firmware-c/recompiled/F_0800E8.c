// F_0800E8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0800E8(u16 arg_0)
{
    u16 s_1, s_2, s_3, t1;
    if (((s32)(s16)(arg_0) < 0)) goto L_0800FC;
    t1 = arg_0;
    s_3 = arg_0;
    s_2 = 0x64;
    if ((s16)t1 <= (s16)0x64) goto L_0800F9;
    s_1 = s_2;
    goto L_0800FB;
L_0800F9:
    s_1 = s_3;
L_0800FB:
    goto L_0800FE;
L_0800FC:
    s_1 = 0;
L_0800FE:
    g_5084 = s_1;
    return;
}
