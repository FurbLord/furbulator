// F_070000 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_070873();
u32 F_0709F1();
void F_070A3B();
void F_070000(void)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_2 = 1;
    s_1 = 0;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = 0;
    s_1 = 0;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = g_5A56;
    F_070A3B(s_1);
    s_1 = 0x40;
    F_070873(s_1);
    s_1 = 0x5A;
    F_070873(s_1);
    s_2 = 0;
    s_1 = 1;
    _rv = F_0709F1(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = g_5A57;
    F_070A3B(s_1);
    return;
}
