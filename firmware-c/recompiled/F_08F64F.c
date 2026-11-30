// F_08F64F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_078730();
u32 F_08F64F(void)
{
    u16 DS, R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t2, t6;
    s32 _rv;
    t2 = far_read((s32)0x9C9AA);
    s_4 = far_read((s32)0x9C9A9);
    s_3 = t2;
    t6 = s_3;
    s_6 = s_4;
    s_5 = t6;
    DS = 9;
    _rv = F_078730(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
