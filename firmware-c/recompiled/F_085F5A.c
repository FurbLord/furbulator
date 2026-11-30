// F_085F5A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06293C();
void F_0635C2();
void F_063A55();
u32 F_08F61B();
u32 F_08F64F();
u32 F_08F66A();
void F_085F5A(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t13, t7;
    s32 _rv;
    _rv = F_08F66A(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = R1;
    if (R2 != 0) goto L_085F96;
    if (s_5 != 0) goto L_085F96;
    g_4FE7 = 0xFF;
    F_06293C();
    g_4FDD = 1;
    g_4FDE = 0;
    g_50A1 = 0;
    g_50A2 = 0;
    t1 = g_50A2;
    g_50A3 = g_50A1;
    g_50A4 = t1;
    g_50F0 = 0;
    g_50F9 = 0;
    F_0635C2();
    F_063A55();
    _rv = F_08F61B(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_085F96:
    s_9 = 0x67E;
    s_8 = 0;
    _rv = F_08F64F(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_7 = R1;
    s_6 = R2;
    s_4 = s_9;
    t7 = s_8;
    s_3 = s_8;
    s_2 = s_7;
    t13 = s_6;
    s_1 = s_6;
    if (t7 < t13) goto L_085FB7;
    if (s_3 != s_1) goto L_085FB1;
    if (s_4 <= s_2) goto L_085FB7;
L_085FB1:
    F_0635C2();
    F_063A55();
    _rv = F_08F61B(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_085FB7:
    return;
}
