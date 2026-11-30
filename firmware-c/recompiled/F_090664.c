// F_090664 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_090664(u16 arg_0, u16 arg_1)
{
    u16 R2;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1))), 0x10);
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0x36);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(3)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 3))), 0x25);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 2))), 0);
    R2 = 0;
    return;
}
