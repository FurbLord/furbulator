// F_08FFE7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_08FFE7(u16 arg_0, u16 arg_1)
{
    u16 R1, R3;
    R3 = arg_0;
    if (arg_1 != 0) goto L_08FFF2;
    if (R3 != 0) goto L_08FFF2;
    R1 = 0xFFF1;
    return R1;
L_08FFF2:
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0x21)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0x21)))) != 0) goto L_08FFFC;
    R1 = 0xFFFF;
    return R1;
L_08FFFC:
    R1 = 0;
    return R1;
}
