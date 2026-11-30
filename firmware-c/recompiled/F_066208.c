// F_066208 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_066208(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    if ((s16)arg_0 <= (s16)0x9FF) goto L_066217;
    s_2 = 0x3BB7;
    s_1 = 0x61;
    goto L_066241;
L_066217:
    if ((s16)arg_0 <= (s16)0x7FF) goto L_066222;
    s_2 = 0x457B;
    s_1 = 0x61;
    goto L_066241;
L_066222:
    if ((s16)arg_0 <= (s16)0x5FF) goto L_06622D;
    s_2 = 0x5903;
    s_1 = 0x61;
    goto L_066241;
L_06622D:
    if ((s16)arg_0 <= (s16)0x3FF) goto L_066238;
    s_2 = 0x4F3F;
    s_1 = 0x61;
    goto L_066241;
L_066238:
    if (((s32)(s16)(arg_0) < 0)) goto L_066241;
    s_2 = 0x62C7;
    s_1 = 0x61;
L_066241:
    R1 = s_2;
    R2 = s_1;
    return ((u32)R2 << 16) | R1;
}
