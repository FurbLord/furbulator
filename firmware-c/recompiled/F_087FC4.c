// F_087FC4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_087FC4(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4, u16 arg_5)
{
    u16 R1, R2, R3, R4, s_1, s_2, s_3, t2;
    s_3 = 0;
L_087FCA:
    t2 = (u16)(((s32)(s16)(s_3) >> 15));
    s_2 = s_3;
    s_1 = arg_4;
    R3 = arg_5;
    R4 = t2;
    if (t2 > arg_5) goto L_087FF6;
    if (R4 != R3) goto L_087FDB;
    if (s_2 >= s_1) goto L_087FF6;
L_087FDB:
    R2 = far_read(((((((s32)((u16)(((s32)(s16)(s_3) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0))));
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_3) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_3) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_0)))) == far_read(((((((s32)((u16)(((s32)(s16)(s_3) >> 15))) + (s32)(arg_3)) + (s32)((u16)((((s32)(s_3) + (s32)(arg_2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_3 + arg_2))))) goto L_087FF2;
    R1 = 1;
    return R1;
L_087FF2:
    s_3 = (u16)(s_3 + 1);
    goto L_087FCA;
L_087FF6:
    R1 = 0;
    return R1;
}
