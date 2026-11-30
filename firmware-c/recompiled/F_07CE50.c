// F_07CE50 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07CE50(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t10, t2;
    t2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    s_2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    t10 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1))));
    s_1 = far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1))));
    R1 = t2;
    R2 = t10;
    return ((u32)R2 << 16) | R1;
}
