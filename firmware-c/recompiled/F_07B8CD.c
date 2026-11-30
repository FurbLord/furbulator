// F_07B8CD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_06F9A9();
void F_074C88();
void F_083EC4();
u32 F_083ED8();
void F_088EEF();
void F_07B8CD(u16 arg_0)
{
    u16 R1, R2, s_1;
    s32 _rv;
    F_088EEF();
    F_074C88();
    if (arg_0 == 0) goto L_07B8E0;
    s_1 = 0x20;
    F_083EC4(s_1);
    goto L_07B8E8;
L_07B8E0:
    s_1 = 0x20;
    _rv = F_083ED8(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_07B8E8:
    _rv = F_06F9A9(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    g_54F8 = g_54EB;
    g_54E0 = 0xC648;
    g_54E1 = 9;
    g_54E3 = 0;
    g_54E4 = 0;
    g_54E2 = 0;
    R2 = 0;
    return;
}
