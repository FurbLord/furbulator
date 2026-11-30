// F_07FFF0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07FFF0(u16 arg_0)
{
    u16 R1, R2;
    R1 = far_read((((s32)(((u16)((((s32)((u16)(arg_0 << 1)) + (s32)(0xFEF3)) >> 16) & 1) + 0xB)) << 16) + (s32)((u16)((u16)(arg_0 << 1) + 0xFEF3))));
    R2 = far_read((((s32)((((u16)((((s32)((u16)(arg_0 << 1)) + (s32)(0xFEF3)) >> 16) & 1) + 0xB) + ((u16)((u16)(arg_0 << 1) + 0xFEF4) == 0))) << 16) + (s32)((u16)((u16)(arg_0 << 1) + 0xFEF4))));
    return;
}
