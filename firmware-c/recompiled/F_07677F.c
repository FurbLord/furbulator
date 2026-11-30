// F_07677F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
void F_07677F(void)
{
    u16 R1, R2, s_1;
    s32 _rv;
    g_4FD5 = (u16)(g_4FD5 + 1);
    if ((s16)g_4FD5 <= (s16)6) goto L_076796;
    g_4FD5 = 0;
L_076796:
    g_4FD4 = far_read((s32)0x9C66F + (s32)(s16)(g_4FD5));
    R1 = 0xC66F;
    R2 = 9;
    if (g_4FD4 != 0) goto L_0767B8;
    s_1 = 0xB;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_0767C0;
L_0767B8:
    s_1 = 0xA;
    _rv = F_05D2E5(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_0767C0:
    return;
}
