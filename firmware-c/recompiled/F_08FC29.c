// F_08FC29 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FE15();
u32 F_08FC29(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t1, t2, t4, t7;
    s32 _rv;
    t1 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    s_4 = (u16)(arg_0 + 1);
    s_3 = t1;
    _rv = F_08FE15(s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = 0;
    t2 = s_2;
    s_2 = 0;
    s_1 = t2;
    t4 = arg_1;
    s_4 = arg_0;
    s_3 = t4;
    _rv = F_08FE15(s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t7 = s_1;
    s_2 = (u16)(R1 | s_2);
    s_1 = t7;
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
