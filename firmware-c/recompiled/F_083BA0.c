// F_083BA0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_083990();
u16 F_083AEC();
void F_083B07();
void F_083B50();
void F_083BA0(void)
{
    u16 DS, R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t1, t4, t5;
    s32 _rv;
    s_3 = 0;
    _rv = F_083990(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t1 = far_read((s32)0x977A9);
    s_6 = far_read((s32)0x977A8);
    s_5 = t1;
    t4 = s_1;
    s_4 = s_2;
    s_3 = t4;
    DS = 9;
    F_083B50(s_6, s_5, s_4, s_3);
    s_3 = 0;
    R1 = F_083AEC(s_3);
    t5 = (u16)(s_1 + (u16)((((s32)(s_2) + (s32)(3)) >> 16) & 1));
    s_6 = (u16)(s_2 + 3);
    s_5 = t5;
    s_4 = R1;
    s_3 = 1;
    F_083B07(s_6, s_5, s_4, s_3);
    return;
}
