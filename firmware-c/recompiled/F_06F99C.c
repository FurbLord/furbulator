// F_06F99C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06F9A9();
u32 F_06F99C(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, t0, t1;
    s32 _rv;
    _rv = F_06F9A9(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t0 = arg_0;
    t1 = arg_1;
    g_4E38 = arg_0;
    g_4E39 = t1;
    R2 = t0;
    return ((u32)R2 << 16) | R1;
}
