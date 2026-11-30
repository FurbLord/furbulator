// F_078009 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_078009(void)
{
    u16 R2, t6;
    io_7940 = 0;
    io_7940 = (u16)((u16)(io_7940 & 0xFFF8) | 2);
    io_7940 = (u16)(io_7940 | 0x800);
    io_7945 = (u16)(io_7945 | 0x100);
    io_7943 = 0;
    io_7941 = 0;
    t6 = (u16)(io_7940 | 0x8000);
    io_7940 = (u16)(io_7940 | 0x8000);
    R2 = t6;
    return;
}
