// F_080C2D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_082882();
void F_080C2D(void)
{
    u16 R2, s_1, s_2, t0;
    g_5A79 = 0;
    g_5A7A = 0;
    g_5A7B = 0;
    io_7960 = 0xA000;
    io_7961 = 0x30;
    io_7963 = 0;
    io_7966 = 1;
    io_7967 = 0x1E03;
    R2 = 0x1E03;
L_080C5F:
    if ((u16)(io_7961 & 0x80) != 0) goto L_080C69;
    goto L_080C5F;
L_080C69:
    s_2 = 0xA;
    s_1 = 0;
    F_082882(s_2, s_1);
    t0 = (u16)(io_7960 | 0x4000);
    io_7960 = (u16)(io_7960 | 0x4000);
    R2 = t0;
    return;
}
