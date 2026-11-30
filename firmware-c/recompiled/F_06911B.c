// F_06911B recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05405E();
u32 F_0731B3();
u32 F_06911B(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t5;
    s32 _rv;
    _rv = F_0731B3(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t2 = far_read((((s32)((((((s32)(g_0C53) + (s32)((u16)((((s32)(g_0C52) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) + ((u16)(g_0C52 + 3) == 0)) & 0x3F)) << 16) + (s32)((u16)(g_0C52 + 3))));
    s_7 = far_read((((((s32)(g_0C53) + (s32)((u16)((((s32)(g_0C52) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_0C52 + 2))));
    s_6 = t2;
    s_5 = 1;
    t5 = s_1;
    s_4 = s_2;
    s_3 = t5;
    _rv = F_05405E(s_7, s_6, s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
