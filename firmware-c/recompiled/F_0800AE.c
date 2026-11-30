// F_0800AE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0800AE(u16 arg_0)
{
    u16 s_1, s_2, s_3, t1;
    if (((s32)(s16)(arg_0) < 0)) goto L_0800C2;
    t1 = arg_0;
    s_3 = arg_0;
    s_2 = 0x64;
    if ((s16)t1 <= (s16)0x64) goto L_0800BF;
    s_1 = s_2;
    goto L_0800C1;
L_0800BF:
    s_1 = s_3;
L_0800C1:
    goto L_0800C4;
L_0800C2:
    s_1 = 0;
L_0800C4:
    g_5082 = s_1;
    return;
}
