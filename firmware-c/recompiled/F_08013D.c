// F_08013D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07976E();
void F_08013D(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, t0, t1, t2, t3, t4, t5;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    if (arg_0 == 0) goto L_08014F;
    if (arg_0 == 2) goto L_080157;
    if (arg_0 == 3) goto L_08015F;
    goto L_080167;
L_08014F:
    t0 = s_2;
    t1 = s_1;
    g_50AD = s_2;
    g_50AE = t1;
    R2 = t0;
    goto L_080167;
L_080157:
    t2 = s_2;
    t3 = s_1;
    g_50AB = s_2;
    g_50AC = t3;
    R2 = t2;
    goto L_080167;
L_08015F:
    t4 = s_2;
    t5 = s_1;
    g_50AF = s_2;
    g_50B0 = t5;
    R2 = t4;
    goto L_080167;
L_080167:
    g_4FE1 = arg_0;
    return;
}
