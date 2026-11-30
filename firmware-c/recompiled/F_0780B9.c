// F_0780B9 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_089877();
void F_08E126();
void F_0780B9(void)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_3 = 4;
    s_2 = 0xE;
    s_1 = 6;
    _rv = F_089877(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = 4;
    s_2 = 0xF;
    s_1 = 7;
    _rv = F_089877(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = 1;
    s_2 = 0xF;
    s_1 = 6;
    _rv = F_089877(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    F_08E126();
    return;
}
