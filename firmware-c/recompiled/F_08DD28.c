// F_08DD28 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
void F_06225C();
u32 F_067C6E();
u32 F_07976E();
void F_08CFC4();
void F_08DDDE();
void F_08DD28(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t2, t3;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    t2 = (u16)(s_4 - g_50D3);
    t3 = (u16)((u16)(s_3 + (u16)~g_50D4) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50D3))) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)((u16)(s_3 + (u16)~g_50D4) + (u16)(((((s32)(s_4) + (s32)((u16)~(u16)(g_50D3))) + (s32)(1)) >> 16) & 1));
    s_2 = t2;
    R2 = 0x50D3;
    if (t3 < 0) goto L_08DD60;
    if (s_1 != 0) goto L_08DD41;
    if (s_2 <= 0xC) goto L_08DD60;
L_08DD41:
    F_06225C();
    g_4FCC = 1;
    s_7 = 0x25;
    s_6 = 1;
    s_5 = 0;
    _rv = F_067C6E(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = 3;
    F_08CFC4(s_5);
    return;
L_08DD60:
    if (g_4FCA != 1) goto L_08DD83;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50D3 = R1;
    g_50D4 = R2;
    if (g_4FCB != 0) goto L_08DD7B;
    s_5 = 9;
    _rv = F_05D2E5(s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_08DD7B:
    s_5 = 8;
    F_08CFC4(s_5);
L_08DD83:
    if (g_4FC8 != 1) goto L_08DD95;
    g_4FC8 = 0;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50D3 = R1;
    g_50D4 = R2;
L_08DD95:
    if (g_4FC9 != 1) goto L_08DDB1;
    g_4FC9 = 0;
    g_4FCD = g_4FE7;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_50D3 = R1;
    g_50D4 = R2;
    F_08DDDE();
L_08DDB1:
    return;
}
