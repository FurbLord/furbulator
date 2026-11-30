// F_0780FE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_077FE9();
void F_0780FE(void)
{
    u16 s_1;
    s_1 = 0;
L_078104:
    if ((s16)s_1 > (s16)0x1F) goto L_07810D;
    s_1 = (u16)(s_1 + 1);
    goto L_078104;
L_07810D:
    F_077FE9();
    s_1 = 0;
L_078111:
    if ((s16)s_1 > (s16)0x9F) goto L_07811B;
    s_1 = (u16)(s_1 + 1);
    goto L_078111;
L_07811B:
    return;
}
