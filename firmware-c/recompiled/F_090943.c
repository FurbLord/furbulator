// F_090943 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_090326();
u16 F_090943(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, t11, t17, t25, t31;
L_090947:
    if ((u16)(far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2))) & 0x80) != 0) goto L_090980;
    s_2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    R1 = F_090326(s_2);
    s_1 = R1;
    s_2 = far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2)));
    R1 = F_090326(s_2);
    if (s_1 == R1) goto L_09096A;
    R1 = 1;
    return R1;
L_09096A:
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != 0) goto L_090973;
    R1 = 0;
    return R1;
L_090973:
    t11 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t11;
    t17 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t17;
    goto L_090947;
L_090980:
    R2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2)))) goto L_09098D;
    R1 = 1;
    return R1;
L_09098D:
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != 0) goto L_090996;
    R1 = 0;
    return R1;
L_090996:
    t25 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t25;
    t31 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t31;
    goto L_090947;
}
