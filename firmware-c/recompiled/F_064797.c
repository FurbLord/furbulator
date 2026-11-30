// F_064797 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06466D();
u16 F_0646D4();
u32 F_06DCAF();
u32 F_08FE15();
u32 F_064797(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t12, t16, t24, t28, t36, t4, t40, t48;
    s32 _rv;
    s_5 = arg_0;
    R1 = F_0646D4(s_5);
    s_4 = R1;
    s_6 = arg_0;
    s_5 = arg_1;
    _rv = F_06DCAF(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_3 = R1;
    s_2 = R2;
    t4 = s_2;
    s_6 = s_3;
    s_5 = t4;
    _rv = F_08FE15(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 != 0xFFFF) goto L_0647C0;
    return ((u32)R2 << 16) | R1;
L_0647C0:
    s_7 = arg_2;
    s_6 = s_1;
    s_5 = s_4;
    _rv = F_06466D(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t12 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(2)) >> 16) & 1));
    s_3 = (u16)(s_3 + 2);
    s_2 = t12;
    t16 = s_2;
    s_6 = s_3;
    s_5 = t16;
    _rv = F_08FE15(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 != 0xFFFF) goto L_0647E6;
    return ((u32)R2 << 16) | R1;
L_0647E6:
    s_7 = (u16)(arg_2 + 1);
    s_6 = s_1;
    s_5 = s_4;
    _rv = F_06466D(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t24 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(2)) >> 16) & 1));
    s_3 = (u16)(s_3 + 2);
    s_2 = t24;
    t28 = s_2;
    s_6 = s_3;
    s_5 = t28;
    _rv = F_08FE15(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 != 0xFFFF) goto L_06480D;
    return ((u32)R2 << 16) | R1;
L_06480D:
    s_7 = (u16)(arg_2 + 2);
    s_6 = s_1;
    s_5 = s_4;
    _rv = F_06466D(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t36 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(2)) >> 16) & 1));
    s_3 = (u16)(s_3 + 2);
    s_2 = t36;
    t40 = s_2;
    s_6 = s_3;
    s_5 = t40;
    _rv = F_08FE15(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    if (s_1 != 0xFFFF) goto L_064834;
    return ((u32)R2 << 16) | R1;
L_064834:
    s_7 = (u16)(arg_2 + 3);
    s_6 = s_1;
    s_5 = s_4;
    _rv = F_06466D(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t48 = (u16)(s_2 + (u16)((((s32)(s_3) + (s32)(2)) >> 16) & 1));
    s_3 = (u16)(s_3 + 2);
    s_2 = t48;
    return ((u32)R2 << 16) | R1;
}
