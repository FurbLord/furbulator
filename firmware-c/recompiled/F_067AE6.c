// F_067AE6 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_067A9D();
u32 F_067AE6(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    if (g_4FE1 == 0) goto L_067B03;
    if (g_4FE1 == 1) goto L_067B09;
    if (g_4FE1 == 2) goto L_067B0F;
    if (g_4FE1 == 3) goto L_067B15;
    goto L_067B18;
L_067B03:
    s_1 = g_5084;
    goto L_067B18;
L_067B09:
    s_1 = g_5082;
    goto L_067B18;
L_067B0F:
    s_1 = g_5083;
    goto L_067B18;
L_067B15:
    s_1 = 0;
    goto L_067B18;
L_067B18:
    s_4 = arg_0;
    s_3 = g_4FE1;
    s_2 = s_1;
    _rv = F_067A9D(s_4, s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
