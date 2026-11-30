// F_066161 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_066161(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    if ((s16)arg_0 <= (s16)0xDF5) goto L_066170;
    s_2 = 0x6C8B;
    s_1 = 0x61;
    goto L_06619A;
L_066170:
    if ((s16)arg_0 <= (s16)0xBF5) goto L_06617B;
    s_2 = 0xCE33;
    s_1 = 0x61;
    goto L_06619A;
L_06617B:
    if ((s16)arg_0 <= (s16)0x745) goto L_066186;
    s_2 = 0x9183;
    s_1 = 0x62;
    goto L_06619A;
L_066186:
    if ((s16)arg_0 <= (s16)0x545) goto L_066191;
    s_2 = 0x2FDB;
    s_1 = 0x62;
    goto L_06619A;
L_066191:
    if (((s32)(s16)(arg_0) < 0)) goto L_06619A;
    s_2 = 0xF32B;
    s_1 = 0x62;
L_06619A:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
