// F_052182 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_051AB1();
u32 F_051FB2();
void F_052C28();
void F_0543F7();
void F_07DC2B();
void F_07DC2F();
void F_052182(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    F_07DC2B();
    s_1 = 0;
L_05218A:
    if ((s16)s_1 > (s16)3) goto L_0521A1;
    s_4 = s_1;
    s_3 = 0;
    s_2 = 1;
    _rv = F_051AB1(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = (u16)(s_1 + 1);
    goto L_05218A;
L_0521A1:
    _rv = F_051FB2(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_0543F7();
    F_052C28();
    g_5AB8 = 0xFFFF;
    F_07DC2F();
    R1 = 0;
    return;
}
