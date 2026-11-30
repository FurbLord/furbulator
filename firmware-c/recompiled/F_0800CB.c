// F_0800CB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0800CB(u16 arg_0)
{
    u16 s_1, s_2, s_3, t1;
    if (((s32)(s16)(arg_0) < 0)) goto L_0800DF;
    t1 = arg_0;
    s_3 = arg_0;
    s_2 = 0x64;
    if ((s16)t1 <= (s16)0x64) goto L_0800DC;
    s_1 = s_2;
    goto L_0800DE;
L_0800DC:
    s_1 = s_3;
L_0800DE:
    goto L_0800E1;
L_0800DF:
    s_1 = 0;
L_0800E1:
    g_5083 = s_1;
    return;
}
