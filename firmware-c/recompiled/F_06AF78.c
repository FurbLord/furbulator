// F_06AF78 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06AF78(u16 arg_0)
{
    u16 R2;
    io_7050 = (u16)(io_7050 & 0xFF0F);
    io_7050 = (u16)((u16)(io_7050 | arg_0) | 1);
    R2 = 0x7050;
    return;
}
