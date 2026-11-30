// F_0909A4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0909A4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, R3, R4, _c0909AF, _c0909BB, _c0909CD, _c0909DC, flag_C;
    R1 = arg_1;
    R2 = (u16)(arg_1 & 0x7F80);
    R3 = 0;
    if ((u16)(arg_1 & 0x7F80) != 0x7F80) goto L_0909B5;
    _c0909AF = (u16)(R1 & 0x3F) != 0;
    R1 = (u16)(R1 & 0x3F);
    if (_c0909AF) goto L_0909C1;
    R1 = arg_0;
    if (arg_0 != 0) goto L_0909C1;
L_0909B5:
    R1 = arg_3;
    R2 = (u16)(arg_3 & 0x7F80);
    if ((u16)(arg_3 & 0x7F80) != 0x7F80) goto L_0909C5;
    _c0909BB = (u16)(R1 & 0x3F) != 0;
    R1 = (u16)(R1 & 0x3F);
    if (_c0909BB) goto L_0909C1;
    R1 = arg_2;
    if (arg_2 == 0) goto L_0909C5;
L_0909C1:
    R1 = 1;
    return R1;
L_0909C5:
    R1 = arg_1;
    R2 = (u16)(arg_1 & 0x8000);
    if ((u16)(arg_1 & 0x8000) != 0x8000) goto L_0909CD;
    R3 = 0xFFFE;
L_0909CD:
    _c0909CD = (u16)(R1 & 0x7FFF) != 0;
    R1 = (u16)(R1 & 0x7FFF);
    if (_c0909CD) goto L_0909E5;
    R1 = arg_0;
    if (arg_0 != 0) goto L_0909E5;
    R1 = arg_3;
    R2 = (u16)(arg_3 & 0x8000);
    if ((u16)(arg_3 & 0x8000) != 0x8000) goto L_0909DC;
    R3 = 0xFFFE;
L_0909DC:
    _c0909DC = (u16)(R1 & 0x7FFF) != 0;
    R1 = (u16)(R1 & 0x7FFF);
    if (_c0909DC) goto L_0909E5;
    R1 = arg_2;
    if (arg_2 != 0) goto L_0909E5;
    R1 = 0;
    goto L_090A00;
L_0909E5:
    R1 = (u16)(arg_1 ^ arg_3);
    R2 = arg_3;
    if (((s32)(s16)((arg_1 ^ arg_3)) < 0)) goto L_0909F6;
    R1 = arg_1;
    R2 = arg_3;
    flag_C = (u16)(((((s32)(arg_1) + (s32)((u16)~(u16)(arg_3))) + (s32)(1)) >> 16) & 1);
    if (arg_1 > arg_3) goto L_0909FC;
    if (flag_C == 0) goto L_0909FA;
    R1 = arg_0;
    R2 = arg_2;
    flag_C = (u16)(((((s32)(arg_0) + (s32)((u16)~(u16)(arg_2))) + (s32)(1)) >> 16) & 1);
    if (arg_0 > arg_2) goto L_0909FC;
    if (flag_C == 0) goto L_0909FA;
    R1 = 0;
    goto L_090A00;
L_0909F6:
    R1 = arg_1;
    R3 = 0;
    if (arg_1 <= R2) goto L_0909FC;
L_0909FA:
    R4 = 0xFFFF;
    goto L_0909FE;
L_0909FC:
    R4 = 1;
    goto L_0909FE;
L_0909FE:
    R1 = (u16)(R3 ^ R4);
L_090A00:
    return R1;
}
