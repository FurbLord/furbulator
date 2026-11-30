// F_05FC38 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05FC38(void)
{
    u16 R2, s_1, s_2, t4;
    io_7A3E = 1;
    s_2 = (u16)(io_7A54 & 0x100);
    g_0C4B = 0xFFFF;
    g_0C4C = 2;
    R2 = 0xFFFF;
L_05FC51:
    if (s_2 != 0) goto L_05FC78;
    t4 = (u16)((u16)(g_0C4C + 0xFFFF) + (u16)((((s32)(g_0C4B) + (s32)(0xFFFF)) >> 16) & 1));
    g_0C4B = (u16)(g_0C4B + 0xFFFF);
    g_0C4C = t4;
    s_1 = g_0C4B;
    R2 = t4;
    if (g_0C4C != 0xFFFF) goto L_05FC6F;
    if (s_1 != 0xFFFF) goto L_05FC6F;
    goto L_05FC78;
L_05FC6F:
    s_2 = (u16)(io_7A54 & 0x100);
    goto L_05FC51;
L_05FC78:
    io_7A54 = 0x100;
    io_7A3E = 0;
    g_0C5C = 0;
    R2 = 0;
    return;
}
