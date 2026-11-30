// F_09064C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_09064C(u16 arg_0, u16 arg_1)
{
    u16 R2;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0x7D4);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 2))), 8);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1))), 0x17);
    R2 = 0x17;
    return;
}
