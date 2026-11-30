// F_06AF94 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AF94(u16 arg_0, u16 arg_1)
{
    u16 R2;
    io_7050 = (u16)((u16)(arg_0 ^ 0xFFFF) & io_7050);
    io_7050 = (u16)((u16)(arg_0 & arg_1) | io_7050);
    R2 = 0x7050;
    return;
}
