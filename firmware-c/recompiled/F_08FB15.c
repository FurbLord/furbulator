// F_08FB15 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08FB15(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5, u16 arg_6, u16 arg_7)
{
    u16 R1, R2, R3, R4, _c08FB20, _c08FB32, _c08FB4A, _c08FB5F, flag_C;
    R1 = arg_3;
    R2 = (u16)(arg_3 & 0x7FF0);
    R3 = 0;
    if ((u16)(arg_3 & 0x7FF0) != 0x7FF0) goto L_08FB2C;
    _c08FB20 = (u16)(R1 & 0xF) != 0;
    R1 = (u16)(R1 & 0xF);
    if (_c08FB20) goto L_08FB3E;
    R1 = arg_2;
    if (arg_2 != 0) goto L_08FB3E;
    R1 = arg_1;
    if (arg_1 != 0) goto L_08FB3E;
    R1 = arg_0;
    if (arg_0 != 0) goto L_08FB3E;
L_08FB2C:
    R1 = arg_7;
    R2 = (u16)(arg_7 & 0x7FF0);
    if ((u16)(arg_7 & 0x7FF0) != 0x7FF0) goto L_08FB42;
    _c08FB32 = (u16)(R1 & 0xF) != 0;
    R1 = (u16)(R1 & 0xF);
    if (_c08FB32) goto L_08FB3E;
    R1 = arg_6;
    if (arg_6 != 0) goto L_08FB3E;
    R1 = arg_5;
    if (arg_5 != 0) goto L_08FB3E;
    R1 = arg_4;
    if (arg_4 == 0) goto L_08FB42;
L_08FB3E:
    R1 = 1;
    return R1;
L_08FB42:
    R1 = arg_3;
    R2 = (u16)(arg_3 & 0x8000);
    if ((u16)(arg_3 & 0x8000) != 0x8000) goto L_08FB4A;
    R3 = 0xFFFE;
L_08FB4A:
    _c08FB4A = (u16)(R1 & 0x7FFF) != 0;
    R1 = (u16)(R1 & 0x7FFF);
    if (_c08FB4A) goto L_08FB6E;
    R1 = arg_2;
    if (arg_2 != 0) goto L_08FB6E;
    R1 = arg_1;
    if (arg_1 != 0) goto L_08FB6E;
    R1 = arg_0;
    if (arg_0 != 0) goto L_08FB6E;
    R1 = arg_7;
    R2 = (u16)(arg_7 & 0x8000);
    if ((u16)(arg_7 & 0x8000) != 0x8000) goto L_08FB5F;
    R3 = 0xFFFE;
L_08FB5F:
    _c08FB5F = (u16)(R1 & 0x7FFF) != 0;
    R1 = (u16)(R1 & 0x7FFF);
    if (_c08FB5F) goto L_08FB6E;
    R1 = arg_6;
    if (arg_6 != 0) goto L_08FB6E;
    R1 = arg_5;
    if (arg_5 != 0) goto L_08FB6E;
    R1 = arg_4;
    if (arg_4 != 0) goto L_08FB6E;
    R1 = 0;
    goto L_08FB93;
L_08FB6E:
    R1 = (u16)(arg_3 ^ arg_7);
    R2 = arg_7;
    if (((s32)(s16)((arg_3 ^ arg_7)) < 0)) goto L_08FB89;
    R1 = arg_3;
    R2 = arg_7;
    flag_C = (u16)(((((s32)(arg_3) + (s32)((u16)~(u16)(arg_7))) + (s32)(1)) >> 16) & 1);
    if (arg_3 > arg_7) goto L_08FB8F;
    if (flag_C == 0) goto L_08FB8D;
    R1 = arg_2;
    R2 = arg_6;
    flag_C = (u16)(((((s32)(arg_2) + (s32)((u16)~(u16)(arg_6))) + (s32)(1)) >> 16) & 1);
    if (arg_2 > arg_6) goto L_08FB8F;
    if (flag_C == 0) goto L_08FB8D;
    R1 = arg_1;
    R2 = arg_5;
    flag_C = (u16)(((((s32)(arg_1) + (s32)((u16)~(u16)(arg_5))) + (s32)(1)) >> 16) & 1);
    if (arg_1 > arg_5) goto L_08FB8F;
    if (flag_C == 0) goto L_08FB8D;
    R1 = arg_0;
    R2 = arg_4;
    flag_C = (u16)(((((s32)(arg_0) + (s32)((u16)~(u16)(arg_4))) + (s32)(1)) >> 16) & 1);
    if (arg_0 > arg_4) goto L_08FB8F;
    if (flag_C == 0) goto L_08FB8D;
    R1 = 0;
    goto L_08FB93;
L_08FB89:
    R1 = arg_3;
    R3 = 0;
    if (arg_3 <= R2) goto L_08FB8F;
L_08FB8D:
    R4 = 0xFFFF;
    goto L_08FB91;
L_08FB8F:
    R4 = 1;
    goto L_08FB91;
L_08FB91:
    R1 = (u16)(R3 ^ R4);
L_08FB93:
    return R1;
}
