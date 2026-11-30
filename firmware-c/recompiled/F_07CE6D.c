// F_07CE6D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07CE6D(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R2, t9;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), arg_2);
    t9 = arg_3;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1))), arg_3);
    R2 = t9;
    return;
}
