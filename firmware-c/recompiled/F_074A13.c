// F_074A13 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05CF05();
void F_069FBC();
void F_06A5CB();
void F_074A13(void)
{
    u16 R1, R2;
    s32 _rv;
    g_5325 = 0x2FF;
    F_06A5CB();
    if (g_53FD == 8) goto L_074A37;
    if (g_53FD == 9) goto L_074A37;
    if (g_4E7F != 5) goto L_074A35;
    g_533C = 2;
L_074A35:
    _rv = F_05CF05(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_074A37:
    g_4F9A = 0;
    F_069FBC();
    return;
}
