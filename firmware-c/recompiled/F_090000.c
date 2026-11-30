// F_090000 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_090624();
void F_090628();
u32 F_091761();
u16 F_091DFE();
u32 F_090000(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, R3, R4, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t4;
    s32 _rv;
    F_090624();
    s_7 = arg_0;
    t2 = arg_2;
    s_6 = arg_1;
    s_5 = t2;
    t4 = arg_4;
    s_4 = arg_3;
    s_3 = t4;
    _rv = F_091761(s_7, s_6, s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    F_090628();
    R3 = s_1;
    R4 = s_2;
    if ((s_1 != 0) && (!(((s32)(s16)(s_1) < 0)))) goto L_090031;
    if (R3 != 0) goto L_090026;
    if (R4 >= 0) goto L_090031;
L_090026:
    s_3 = s_2;
    R1 = F_091DFE(s_3);
    R1 = 0xFFFF;
    R2 = 0xFFFF;
    return ((u32)R2 << 16) | R1;
L_090031:
    R1 = s_1;
    R2 = arg_4;
    R3 = arg_3;
    R4 = s_2;
    if (s_1 != arg_4) goto L_090039;
    if (R4 == R3) goto L_090044;
L_090039:
    s_3 = g_403A;
    R1 = F_091DFE(s_3);
L_090044:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
