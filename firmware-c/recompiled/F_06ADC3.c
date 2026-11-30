// F_06ADC3 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06ADC3(u16 arg_0)
{
    u16 s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t11, t16, t5;
    s32 t0;
    t0 = ((s32)(s16)(arg_0) * (s32)(s16)(0xC8));
    s_8 = (u16)(t0);
    s_7 = (u16)(((s32)(s16)((u16)(t0)) >> 15));
    s_6 = 0;
    s_5 = 0;
L_06ADD6:
    s_4 = s_6;
    t5 = s_5;
    s_3 = s_5;
    s_2 = s_8;
    t11 = s_7;
    s_1 = s_7;
    if (t5 > t11) goto L_06ADEF;
    if (s_3 != s_1) goto L_06ADE8;
    if (s_4 >= s_2) goto L_06ADEF;
L_06ADE8:
    t16 = (u16)(s_5 + (u16)((((s32)(s_6) + (s32)(1)) >> 16) & 1));
    s_6 = (u16)(s_6 + 1);
    s_5 = t16;
    goto L_06ADD6;
L_06ADEF:
    return;
}
