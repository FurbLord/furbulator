// F_0870D5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06F99C();
u32 F_06FD8D();
void F_0870D5(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_2 = g_4FDF;
    s_1 = g_4EDE;
    _rv = F_06FD8D(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    _rv = F_06F99C(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
