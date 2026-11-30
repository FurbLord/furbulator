// F_06D5B7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06D4FE();
void F_06D5B7(void)
{
    u16 s_1, s_2;
    s_1 = 0;
L_06D5BD:
    if ((s16)s_1 > (s16)7) goto L_06D5CC;
    s_2 = s_1;
    F_06D4FE(s_2);
    s_1 = (u16)(s_1 + 1);
    goto L_06D5BD;
L_06D5CC:
    return;
}
