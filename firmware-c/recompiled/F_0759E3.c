// F_0759E3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07533C();
void F_07565D();
void F_078751();
void F_0787E8();
u32 F_078B0E();
u16 F_07F3A4();
void F_0759E3(u16 arg_0)
{
    u16 DS, R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t10, t14;
    s32 _rv;
    s_3 = 0;
    s_4 = arg_0;
    R1 = F_07F3A4(s_4);
    s_3 = far_read((s32)0x552D + (s32)(s16)(R1));
    arg_0 = (u16)(arg_0 + 1);
    t10 = R1;
    R1 = (u16)(t10 + 0x552D);
    R2 = 0x552D;
    DS = (u16)((u16)((u16)(((s32)(s16)(t10) >> 15)) + (u16)((((s32)(t10) + (s32)(0x552D)) >> 16) & 1)) & 0x3F);
    if (s_3 == 0) goto L_075A08;
    if (s_3 == 1) goto L_075A1B;
    goto L_075A50;
L_075A08:
    s_4 = arg_0;
    F_07533C(s_4);
    s_5 = 0x536D;
    s_4 = 0;
    F_078751(s_5, s_4);
    goto L_075A50;
L_075A1B:
    s_4 = arg_0;
    F_07533C(s_4);
    s_5 = 0x536D;
    s_4 = 0;
    F_0787E8(s_5, s_4);
    s_7 = 0x5469;
    s_6 = 0;
    s_5 = 0x5483;
    s_4 = 0;
    _rv = F_078B0E(s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    s_7 = 0x536D;
    s_6 = 0;
    t14 = s_1;
    s_5 = s_2;
    s_4 = t14;
    F_07565D(s_7, s_6, s_5, s_4);
    goto L_075A50;
L_075A50:
    return;
}
