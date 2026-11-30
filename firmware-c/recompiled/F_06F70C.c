// F_06F70C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06225C();
void F_0678F6();
u32 F_067AE6();
u32 F_067C6E();
void F_06F6A1();
u32 F_07976E();
u16 F_084859();
void F_08CFC4();
void F_06F70C(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t1, t10, t12, t14, t16, t18, t20, t22, t24, t8;
    s32 _rv;
    s_3 = 0;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    if ((s16)g_50EA <= (s16)3) goto L_06F73D;
    g_50EA = 0;
    t1 = s_1;
    g_50B7 = s_2;
    g_50B8 = t1;
    F_06225C();
    s_5 = 0x18;
    s_4 = 7;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
    goto L_06F908;
L_06F73D:
    g_50EA = (u16)(g_50EA + 1);
    if ((s16)g_4E82 < (s16)0x10) goto L_06F754;
    if ((s16)g_4E82 > (s16)0x10) goto L_06F785;
    goto L_06F8BC;
L_06F754:
    if ((s16)g_4E82 < (s16)4) goto L_06F762;
    if ((s16)g_4E82 > (s16)4) goto L_06F77B;
    goto L_06F8EE;
L_06F762:
    if ((s16)g_4E82 < (s16)2) goto L_06F771;
    if ((s16)g_4E82 <= (s16)2) goto L_06F770;
    goto L_06F908;
L_06F770:
    goto L_06F7A8;
L_06F771:
    if (g_4E82 == 1) goto L_06F779;
    goto L_06F908;
L_06F779:
    goto L_06F8F1;
L_06F77B:
    if (g_4E82 == 8) goto L_06F783;
    goto L_06F908;
L_06F783:
    goto L_06F8EE;
L_06F785:
    if ((s16)g_4E82 < (s16)0x40) goto L_06F794;
    if ((s16)g_4E82 > (s16)0x40) goto L_06F79E;
    goto L_06F7A8;
L_06F794:
    if (g_4E82 == 0x20) goto L_06F79C;
    goto L_06F908;
L_06F79C:
    goto L_06F8EE;
L_06F79E:
    if (g_4E82 == 0x80) goto L_06F7A7;
    goto L_06F908;
L_06F7A7:
    goto L_06F7A8;
L_06F7A8:
    s_4 = 0x32;
    R1 = F_084859(s_4);
    s_3 = R1;
    if ((s16)s_3 > (s16)9) goto L_06F7BD;
    s_4 = 6;
    F_08CFC4(s_4);
    return;
L_06F7BD:
    if ((s16)s_3 > (s16)9) goto L_06F7C2;
L_06F7C0:
    goto L_06F852;
L_06F7C2:
    if ((s16)s_3 > (s16)0x13) goto L_06F7C0;
    if (g_4FE1 == 0) goto L_06F7E3;
    if (g_4FE1 == 1) goto L_06F7FF;
    if (g_4FE1 != 2) goto L_06F7D9;
    goto L_06F81A;
L_06F7D9:
    if (g_4FE1 != 3) goto L_06F7E1;
    goto L_06F835;
L_06F7E1:
    goto L_06F850;
L_06F7E3:
    F_06225C();
    t8 = s_1;
    g_50B7 = s_2;
    g_50B8 = t8;
    s_5 = 0x18;
    s_4 = 4;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
    goto L_06F850;
L_06F7FF:
    F_06225C();
    t10 = s_1;
    g_50B7 = s_2;
    g_50B8 = t10;
    s_5 = 0x18;
    s_4 = 5;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
    goto L_06F850;
L_06F81A:
    F_06225C();
    t12 = s_1;
    g_50B7 = s_2;
    g_50B8 = t12;
    s_5 = 0x18;
    s_4 = 6;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
    goto L_06F850;
L_06F835:
    F_06225C();
    t14 = s_1;
    g_50B7 = s_2;
    g_50B8 = t14;
    s_5 = 0x18;
    s_4 = 3;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
    goto L_06F850;
L_06F850:
    goto L_06F8BA;
L_06F852:
    if ((s16)s_3 <= (s16)0x13) goto L_06F878;
    if ((s16)s_3 > (s16)0x1D) goto L_06F878;
    F_06225C();
    t16 = s_1;
    g_50B7 = s_2;
    g_50B8 = t16;
    s_6 = 0x18;
    s_5 = 2;
    s_4 = 0;
    _rv = F_067C6E(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4F7B = 0;
    goto L_06F8BA;
L_06F878:
    if ((s16)s_3 <= (s16)0x1D) goto L_06F89D;
    if ((s16)s_3 > (s16)0x27) goto L_06F89D;
    F_06225C();
    t18 = s_1;
    g_50B7 = s_2;
    g_50B8 = t18;
    s_6 = 0x18;
    s_5 = 2;
    s_4 = 1;
    _rv = F_067C6E(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4F7B = 0;
    goto L_06F8BA;
L_06F89D:
    if ((s16)s_3 <= (s16)0x27) goto L_06F8BA;
    F_06225C();
    t20 = s_1;
    g_50B7 = s_2;
    g_50B8 = t20;
    s_5 = 0x18;
    s_4 = 0;
    F_0678F6(s_5, s_4);
    g_4F7B = 0;
L_06F8BA:
    goto L_06F908;
L_06F8BC:
    if (g_50EB == 0) goto L_06F8CA;
    F_06F6A1();
    g_50EB = 0;
    goto L_06F8ED;
L_06F8CA:
    F_06225C();
    t22 = s_1;
    g_50B7 = s_2;
    g_50B8 = t22;
    s_6 = 0x1A;
    s_5 = 0;
    s_4 = 0;
    _rv = F_067C6E(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4F7B = 0;
    g_50EB = 1;
L_06F8ED:
    goto L_06F908;
L_06F8EE:
    F_06F6A1();
    goto L_06F908;
L_06F8F1:
    F_06225C();
    t24 = s_1;
    g_50B7 = s_2;
    g_50B8 = t24;
    s_4 = 0xA;
    _rv = F_067AE6(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4F7B = 0;
    goto L_06F908;
L_06F908:
    return;
}
