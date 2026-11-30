// F_068190 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0762DB();
u32 F_068190(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5;
    s32 _rv;
    s_3 = 0;
    s_2 = 0;
    s_1 = g_4FDF;
    s_5 = s_1;
    s_4 = arg_0;
    _rv = F_0762DB(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
