// F_079731 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_079731(void)
{
    u16 R2, t2;
    t2 = (u16)(g_549F + (u16)((((s32)(g_549E) + (s32)(1)) >> 16) & 1));
    g_549E = (u16)(g_549E + 1);
    g_549F = t2;
    io_7935 = (u16)(io_7935 | 1);
    R2 = 0x7935;
    return;
}
