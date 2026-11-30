// F_07CE62 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_07CE62(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, t2;
    t2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    s_1 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    R1 = t2;
    return R1;
}
