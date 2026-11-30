// F_07933D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07933D(u16 arg_0)
{
    u16 R2;
    io_703A = (u16)((u16)(io_703A & 0xFFF3) | (u16)((u16)(arg_0 & 3) << 2));
    R2 = 0x703A;
    return;
}
