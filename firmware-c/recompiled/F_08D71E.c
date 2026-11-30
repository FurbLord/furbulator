// F_08D71E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0644F2();
u32 F_06F99C();
u32 F_07C33E();
void F_08D68B();
void F_08D71E(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    g_58D7 = 1;
    _rv = F_0644F2(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_4EF1 != 0) goto L_08D73E;
    g_4EF1 = 1;
    s_2 = 0xAE3D;
    s_1 = 9;
    _rv = F_06F99C(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_08D73E:
    s_2 = 0xCABF;
    s_1 = 9;
    _rv = F_07C33E(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (g_437E == 0x1000) goto L_08D752;
    goto L_08D795;
L_08D752:
    g_4EF2 = (u16)(g_4EF2 + 1);
    if ((s16)g_4EF2 <= (s16)2) goto L_08D766;
    g_4EF2 = 0;
L_08D766:
    if (g_4EF2 == 0) goto L_08D779;
    if (g_4EF2 == 1) goto L_08D782;
    if (g_4EF2 == 2) goto L_08D78B;
    goto L_08D794;
L_08D779:
    s_1 = 1;
    F_08D68B(s_1);
    goto L_08D794;
L_08D782:
    s_1 = 2;
    F_08D68B(s_1);
    goto L_08D794;
L_08D78B:
    s_1 = 3;
    F_08D68B(s_1);
    goto L_08D794;
L_08D794:
    goto L_08D7A4;
L_08D795:
    if (g_4EF2 != 0xFFFF) goto L_08D7A4;
    s_1 = 1;
    F_08D68B(s_1);
L_08D7A4:
    return;
}
