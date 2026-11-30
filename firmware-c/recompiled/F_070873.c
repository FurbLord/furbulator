// F_070873 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0709F1();
void F_070A3B();
void F_070873(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3;
    s32 _rv;
    s_1 = 0;
L_070879:
    if (s_1 <= 7) goto L_07087E;
    goto L_0708CB;
L_07087E:
    if ((u16)(arg_0 & 0x80) == 0) goto L_070890;
    s_3 = 2;
    s_2 = 1;
    _rv = F_0709F1(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_07089C;
L_070890:
    s_3 = 2;
    s_2 = 0;
    _rv = F_0709F1(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07089C:
    arg_0 = (u16)(arg_0 << 1);
    s_3 = 1;
    s_2 = 0;
    _rv = F_0709F1(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0xC8;
    F_070A3B(s_2);
    s_3 = 1;
    s_2 = 1;
    _rv = F_0709F1(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0xC8;
    F_070A3B(s_2);
    s_1 = (u16)(s_1 + 1);
    goto L_070879;
L_0708CB:
    s_3 = 1;
    s_2 = 0;
    _rv = F_0709F1(s_3, s_2); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0xC8;
    F_070A3B(s_2);
    return;
}
