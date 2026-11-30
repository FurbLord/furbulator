// F_06275C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_06275C(u16 arg_0)
{
    u16 R1, R2;
    s32 _rv;
    if (g_4E9C != 1) goto L_06276F;
    if (arg_0 != 0) goto L_06276F;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4F77 = R1;
    g_4F78 = R2;
L_06276F:
    g_4E9C = arg_0;
    return;
}
