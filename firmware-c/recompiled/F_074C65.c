// F_074C65 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_074C88();
u32 F_074CA0();
u32 F_0884BC();
u32 F_074C65(u16 arg_0)
{
    u16 R1, R2, s_1;
    s32 _rv;
    F_074C88();
    s_1 = arg_0;
    _rv = F_0884BC(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_54FB = R1;
    g_54FC = R2;
    g_5507 = 1;
    _rv = F_074CA0(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
