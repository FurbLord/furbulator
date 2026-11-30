// F_080F4D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_080C80();
u32 F_080EBB();
u16 F_080F4D(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    F_080C80();
    if (g_5A76 <= 0x1000) goto L_080F64;
    if (g_5A77 <= 0x1000) goto L_080F64;
    s_1 = 1;
    goto L_080F66;
L_080F64:
    s_1 = 0;
L_080F66:
    if (s_1 == 0) goto L_080F70;
    _rv = F_080EBB(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((R1 == 0) || (((s32)(s16)(R1) < 0))) goto L_080F70;
    R1 = 1;
    return R1;
L_080F70:
    g_5A73 = 0;
    g_5A76 = 0;
    g_5A77 = 0;
    R1 = 0;
    return R1;
}
