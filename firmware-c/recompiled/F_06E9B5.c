// F_06E9B5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05CF05();
void F_069FBC();
void F_06A5CB();
void F_06E9B5(void)
{
    u16 R1, R2;
    s32 _rv;
    g_5325 = 0x29C;
    F_06A5CB();
    if (g_53FD == 8) goto L_06E9CE;
    if (g_53FD == 9) goto L_06E9CE;
    _rv = F_05CF05(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_06E9CE:
    g_4F83 = 0;
    F_069FBC();
    return;
}
