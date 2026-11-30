// F_08AB14 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08AA7A();
u32 F_08AB14(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_2 = 0;
    s_1 = 0;
    _rv = F_08AA7A(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
