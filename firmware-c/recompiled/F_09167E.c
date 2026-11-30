// F_09167E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08E280();
void F_090624();
void F_090628();
u16 F_091DFE();
void F_09167E(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    u16 R1, R2, R3, R4, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t6, t7;
    s32 _rv;
    F_090624();
    s_9 = arg_0;
    s_1 = arg_2;
    t6 = arg_3;
    t7 = arg_4;
    s_8 = arg_1;
    s_7 = s_1;
    s_6 = t6;
    s_5 = t7;
    s_4 = arg_5;
    _rv = F_08E280(s_9, s_8, s_7, s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    F_090628();
    R3 = s_2;
    R4 = s_3;
    if ((s_2 != 0) && (!(((s32)(s16)(s_2) < 0)))) goto L_0916B3;
    if (R3 != 0) goto L_0916A8;
    if (R4 >= 0) goto L_0916B3;
L_0916A8:
    s_4 = s_3;
    R1 = F_091DFE(s_4);
    R1 = 0xFFFF;
    R2 = 0xFFFF;
    return;
L_0916B3:
    R1 = s_3;
    R2 = s_2;
    return;
}
