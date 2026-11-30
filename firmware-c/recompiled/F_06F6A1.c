// F_06F6A1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06225C();
void F_0678F6();
u32 F_07976E();
u16 F_084859();
void F_06F6A1(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, t1, t3, t5;
    s32 _rv;
    s_4 = 3;
    R1 = F_084859(s_4);
    s_3 = R1;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    F_06225C();
    if (s_3 == 0) goto L_06F6BF;
    if (s_3 == 1) goto L_06F6D8;
    if (s_3 == 2) goto L_06F6F1;
    goto L_06F70A;
L_06F6BF:
    g_4F7B = 0;
    t1 = s_1;
    g_50B7 = s_2;
    g_50B8 = t1;
    s_5 = 0x19;
    s_4 = 0;
    F_0678F6(s_5, s_4);
    goto L_06F70A;
L_06F6D8:
    g_4F7B = 0;
    t3 = s_1;
    g_50B7 = s_2;
    g_50B8 = t3;
    s_5 = 0x19;
    s_4 = 1;
    F_0678F6(s_5, s_4);
    goto L_06F70A;
L_06F6F1:
    g_4F7B = 0;
    t5 = s_1;
    g_50B7 = s_2;
    g_50B8 = t5;
    s_5 = 0x19;
    s_4 = 2;
    F_0678F6(s_5, s_4);
    goto L_06F70A;
L_06F70A:
    return;
}
