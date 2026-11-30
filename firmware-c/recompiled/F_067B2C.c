// F_067B2C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_06779C();
u32 F_067999();
void F_067B2C(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t22, t23;
    s32 _rv;
    s_4 = 0;
    s_3 = 0;
    if (g_4FE1 == 0) goto L_067B4D;
    if (g_4FE1 == 1) goto L_067B53;
    if (g_4FE1 == 2) goto L_067B59;
    if (g_4FE1 == 3) goto L_067B5F;
    goto L_067B62;
L_067B4D:
    s_2 = g_5084;
    goto L_067B62;
L_067B53:
    s_2 = g_5082;
    goto L_067B62;
L_067B59:
    s_2 = g_5083;
    goto L_067B62;
L_067B5F:
    s_2 = 0;
    goto L_067B62;
L_067B62:
    s_6 = arg_0;
    s_5 = g_4FE1;
    R1 = F_06779C(s_6, s_5);
    if (R1 == 0) goto L_067B9C;
    s_7 = arg_0;
    s_6 = g_4FE1;
    s_5 = s_2;
    _rv = F_067999(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    s_1 = s_4;
    if (s_3 != 0) goto L_067B90;
    if (s_1 == 0) goto L_067B9C;
L_067B90:
    g_54D0 = 1;
    t22 = s_4;
    t23 = s_3;
    g_54D1 = s_4;
    g_54D2 = t23;
    R2 = t22;
L_067B9C:
    return;
}
