// F_06619E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06619E(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    if ((s16)arg_0 <= (s16)0xDF5) goto L_0661AD;
    s_2 = 0x3FE4;
    s_1 = 0x5F;
    goto L_0661D7;
L_0661AD:
    if ((s16)arg_0 <= (s16)0xBF5) goto L_0661B8;
    s_2 = 0x66F4;
    s_1 = 0x5F;
    goto L_0661D7;
L_0661B8:
    if ((s16)arg_0 <= (s16)0x745) goto L_0661C3;
    s_2 = 0xB514;
    s_1 = 0x5F;
    goto L_0661D7;
L_0661C3:
    if ((s16)arg_0 <= (s16)0x545) goto L_0661CE;
    s_2 = 0x8E04;
    s_1 = 0x5F;
    goto L_0661D7;
L_0661CE:
    if (((s32)(s16)(arg_0) < 0)) goto L_0661D7;
    s_2 = 0xDC24;
    s_1 = 0x5F;
L_0661D7:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
