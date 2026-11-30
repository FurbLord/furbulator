// F_079CB2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FE84();
void F_079CB2(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t0, t1;
    s32 _rv;
    t0 = arg_0;
    t1 = arg_1;
    s_1 = 1;
    s_2 = 0x5180;
    s_3 = t1;
    s_4 = t0;
    _rv = F_08FE84(s_4, s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_531A = R1;
    g_531B = 0;
    g_549D = 1;
    return;
}
