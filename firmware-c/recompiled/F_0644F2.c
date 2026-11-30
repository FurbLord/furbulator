// F_0644F2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_064128();
u32 F_0644F2(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_2 = 0x540E;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((u16)(g_540E & 0x80) == 0) goto L_06450D;
    g_5468 = 1;
L_06450D:
    s_2 = 0x5419;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x5424;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x542F;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x543A;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x5445;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x5450;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0x545B;
    s_1 = 0;
    _rv = F_064128(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return ((u32)R2 << 16) | R1;
}
