// F_0730BC recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0730BC(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, t1, t2;
    t1 = (u16)((u16)(arg_1 + 0xFFFF) + (u16)((((s32)(arg_0) + (s32)(0xFFFF)) >> 16) & 1));
    t2 = (u16)(arg_0 + 0xFFFF);
    io_7A34 = (((u16)((u16)(arg_1 + 0xFFFF) + (u16)((((s32)(arg_0) + (s32)(0xFFFF)) >> 16) & 1)) >> 4) >> 4);
    io_7A34 = (u16)(t1 & 0xFF);
    io_7A34 = (u16)((((s32)(t2) >> 4) >> 4));
    io_7A34 = (u16)(t2 & 0xFF);
    io_7A34 = 0;
    io_7A34 = 0;
    io_7A34 = 2;
    io_7A34 = 0;
    io_7A37 = 0x100;
    R1 = 0x100;
    R2 = 2;
    return;
}
