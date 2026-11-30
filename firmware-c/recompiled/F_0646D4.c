// F_0646D4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_090F7F();
u32 F_091C93();
u16 F_0646D4(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    if ((s16)arg_0 <= (s16)0x4FFF) goto L_064712;
    if (g_540B == 0xA00) goto L_06470D;
    if (g_5408 == 0xFFFF) goto L_0646F4;
    s_1 = g_5408;
    _rv = F_091C93(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_0646F4:
    s_3 = 0xBECC;
    s_2 = 9;
    s_1 = 0;
    _rv = F_090F7F(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_5408 = R1;
    g_540B = 0xA00;
L_06470D:
    R1 = g_5408;
    return R1;
L_064712:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_06474D;
    if (g_540D == 0x800) goto L_064748;
    if (g_540A == 0xFFFF) goto L_06472F;
    s_1 = g_540A;
    _rv = F_091C93(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_06472F:
    s_3 = 0xBEE1;
    s_2 = 9;
    s_1 = 0;
    _rv = F_090F7F(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_540A = R1;
    g_540D = 0x800;
L_064748:
    R1 = g_540A;
    return R1;
L_06474D:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_064756;
    R1 = g_5403;
    return R1;
L_064756:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_064791;
    if (g_540C == 0x400) goto L_06478C;
    if (g_5409 == 0xFFFF) goto L_064773;
    s_1 = g_5409;
    _rv = F_091C93(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_064773:
    s_3 = 0xBEE1;
    s_2 = 9;
    s_1 = 0;
    _rv = F_090F7F(s_3, s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_5409 = R1;
    g_540C = 0x400;
L_06478C:
    R1 = g_5409;
    return R1;
L_064791:
    R1 = g_5402;
    return R1;
}
