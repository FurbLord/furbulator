// F_069C32 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_069924();
u32 F_069A3C();
u32 F_078879();
u32 F_069C32(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t1, t10, t4;
    s32 _rv;
    t1 = arg_1;
    s_6 = arg_0;
    s_5 = t1;
    R1 = F_069924(s_6, s_5);
    s_4 = R1;
    if (s_4 != 0xFFFF) goto L_069C49;
    R1 = 0xFFFF;
    R2 = 0xFFFF;
    return ((u32)R2 << 16) | R1;
L_069C49:
    t4 = arg_1;
    s_8 = arg_0;
    s_7 = t4;
    s_6 = 0;
    s_5 = 0x14;
    _rv = F_069A3C(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    s_1 = s_3;
    if (s_2 != 0xFFFF) goto L_069C69;
    if (s_1 != 0xFFFF) goto L_069C69;
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
L_069C69:
    s_8 = 0;
    s_7 = 0x14;
    t10 = s_2;
    s_6 = s_3;
    s_5 = t10;
    _rv = F_078879(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
