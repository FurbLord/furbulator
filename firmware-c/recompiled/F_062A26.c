// F_062A26 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_062A26(u16 arg_0)
{
    u16 s_1, s_2, s_3, t1;
    if (((s32)(s16)(arg_0) < 0)) goto L_062A3A;
    t1 = arg_0;
    s_3 = arg_0;
    s_2 = 0x64;
    if ((s16)t1 <= (s16)0x64) goto L_062A37;
    s_1 = s_2;
    goto L_062A39;
L_062A37:
    s_1 = s_3;
L_062A39:
    goto L_062A3C;
L_062A3A:
    s_1 = 0;
L_062A3C:
    g_5080 = s_1;
    return;
}
