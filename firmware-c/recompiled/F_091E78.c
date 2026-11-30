// F_091E78 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_091E78(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    u16 R2, t11, t3;
    t3 = arg_4;
    far_write((((((s32)(arg_3) + (s32)((u16)((((s32)(arg_2) + (s32)(0x14)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_2 + 0x14))), arg_4);
    R2 = t3;
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(0xB)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 0xB)))) != 0) goto L_091E91;
    t11 = arg_5;
    far_write((((((s32)(arg_3) + (s32)((u16)((((s32)(arg_2) + (s32)(0x11)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_2 + 0x11))), arg_5);
    R2 = t11;
L_091E91:
    return;
}
