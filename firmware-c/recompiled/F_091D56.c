// F_091D56 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091D56(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2;
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0xB)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0xB)))) == 0) goto L_091D69;
    R1 = far_read((((((s32)(arg_3) + (s32)((u16)((((s32)(arg_2) + (s32)(0x14)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_2 + 0x14))));
    R2 = 0;
    return ((u32)R2 << 16) | R1;
L_091D69:
    R1 = far_read((((((s32)(arg_3) + (s32)((u16)((((s32)(arg_2) + (s32)(0x14)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_2 + 0x14))));
    R2 = far_read((((((s32)(arg_3) + (s32)((u16)((((s32)(arg_2) + (s32)(0x11)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_2 + 0x11))));
    return ((u32)R2 << 16) | R1;
}
