// F_076657 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0761B4();
u16 F_076323();
void F_07633E();
void F_0765B7();
void F_076657(void)
{
    u16 DS, R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t1, t4, t6, t7;
    s32 _rv;
    s_3 = 0;
    _rv = F_0761B4(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t1 = far_read((s32)0x977AB);
    s_6 = far_read((s32)0x977AA);
    s_5 = t1;
    t4 = s_1;
    s_4 = s_2;
    s_3 = t4;
    DS = 9;
    F_0765B7(s_6, s_5, s_4, s_3);
    s_3 = 0;
    R1 = F_076323(s_3);
    t6 = s_1;
    s_8 = s_2;
    s_7 = t6;
    t7 = (u16)(s_1 + (u16)((((s32)(s_2) + (s32)(3)) >> 16) & 1));
    s_6 = (u16)(s_2 + 3);
    s_5 = t7;
    s_4 = R1;
    s_3 = 1;
    F_07633E(s_8, s_7, s_6, s_5, s_4, s_3);
    return;
}
