// F_06FD70 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06F9A9();
u32 F_06FD70(u16 arg_0)
{
    u16 R1, R2;
    s32 _rv;
    _rv = F_06F9A9(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_4E45 = arg_0;
    return ((u32)R2 << 16) | R1;
}
