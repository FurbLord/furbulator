// F_079C36 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FE84();
u32 F_091EFB();
u32 F_079C36(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t0, t1, t10, t2, t3, t5;
    s32 _rv;
    t0 = arg_0;
    t1 = arg_1;
    s_3 = 0;
    s_4 = 0xE10;
    s_5 = t1;
    s_6 = t0;
    _rv = F_08FE84(s_6, s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t2 = s_2;
    t3 = s_1;
    s_3 = 0;
    s_4 = 0x30;
    s_5 = t3;
    s_6 = t2;
    _rv = F_08FE84(s_6, s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t5 = s_2;
    s_3 = s_1;
    s_4 = t5;
    s_5 = 2;
    s_6 = 0xA300;
    _rv = F_091EFB(s_6, s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t10 = (u16)((u16)(arg_1 + (u16)~R2) + (u16)(((((s32)(arg_0) + (s32)((u16)~(u16)(R1))) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 - R1);
    arg_1 = t10;
    R1 = arg_0;
    R2 = arg_1;
    return ((u32)R2 << 16) | R1;
}
