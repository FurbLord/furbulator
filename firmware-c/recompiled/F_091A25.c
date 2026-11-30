// F_091A25 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_091A25(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    u16 R1, R2, R3, R4, s_1, s_2, t1, t12, t13, t18, t22, t23, t6, t7;
    t1 = arg_1;
    s_1 = arg_0;
    t6 = (u16)((u16)(arg_3 + 0xFFFF) + (u16)((((s32)(arg_2) + (s32)(0xFFFF)) >> 16) & 1));
    t7 = (u16)(arg_2 + 0xFFFF);
    s_2 = (u16)((u16)(arg_3 + 0xFFFF) + (u16)((((s32)(arg_2) + (s32)(0xFFFF)) >> 16) & 1));
    R2 = t6;
    R3 = t7;
    R4 = t1;
L_091A34:
    t12 = (u16)((u16)(arg_5 + 0xFFFF) + (u16)((((s32)(arg_4) + (s32)(0xFFFF)) >> 16) & 1));
    t13 = (u16)(arg_4 + 0xFFFF);
    arg_4 = (u16)(arg_4 + 0xFFFF);
    arg_5 = t12;
    R1 = t12;
    R2 = t13;
    if (t12 != 0xFFFF) goto L_091A43;
    R2 = arg_4;
    if (arg_4 == 0xFFFF) goto L_091A50;
L_091A43:
    t18 = (u16)(s_2 + (u16)((((s32)(R3) + (s32)(1)) >> 16) & 1));
    s_2 = (u16)(s_2 + (u16)((((s32)(R3) + (s32)(1)) >> 16) & 1));
    t22 = far_read((((s32)((t18 & 0x3F)) << 16) + (s32)((u16)(R3 + 1))));
    t23 = s_1;
    far_write((((s32)((R4 & 0x3F)) << 16) + (s32)(s_1)), far_read((((s32)((t18 & 0x3F)) << 16) + (s32)((u16)(R3 + 1)))));
    s_1 = (u16)(t23 + 1);
    R1 = t22;
    R2 = (u16)(t23 + 1);
    R3 = (u16)(R3 + 1);
    R4 = (u16)(R4 + (u16)((((s32)(t23) + (s32)(1)) >> 16) & 1));
    goto L_091A34;
L_091A50:
    R1 = arg_0;
    R2 = arg_1;
    return;
}
