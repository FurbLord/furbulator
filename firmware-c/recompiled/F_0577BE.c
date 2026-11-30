// F_0577BE recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_057579();
void F_0577BE(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t14, t6;
    if ((s16)g_5A37 <= (s16)0xEF) goto L_0577CE;
    g_5A37 = 0;
    goto L_0577D7;
L_0577CE:
    g_5A37 = (u16)(g_5A37 + 1);
L_0577D7:
    if ((u16)((io_707F >> 4) & 1) != 0) goto L_05781A;
    s_4 = 0;
    s_3 = (u16)((u16)~g_5A37 + 0xF0);
    t6 = (u16)((u16)((u16)(((s32)(s16)(g_5A37) >> 15)) + 9) + (u16)((((s32)(g_5A37) + (s32)(0x9A22)) >> 16) & 1));
    s_2 = (u16)(g_5A37 + 0x9A22);
    s_1 = t6;
    F_057579();
    s_4 = (u16)((u16)~g_5A37 + 0xF1);
    s_3 = 0xEF;
    s_2 = 0x9A22;
    s_1 = 9;
    F_057579();
    R1 = 0x9A22;
    R2 = 0x9A22;
    goto L_057853;
L_05781A:
    s_4 = 0;
    s_3 = (u16)((u16)~g_5A37 + 0xF0);
    t14 = (u16)((u16)((u16)(((s32)(s16)(g_5A37) >> 15)) + 9) + (u16)((((s32)(g_5A37) + (s32)(0x9B12)) >> 16) & 1));
    s_2 = (u16)(g_5A37 + 0x9B12);
    s_1 = t14;
    F_057579();
    s_4 = (u16)((u16)~g_5A37 + 0xF1);
    s_3 = 0xEF;
    s_2 = 0x9B12;
    s_1 = 9;
    F_057579();
    R1 = 0x9B12;
    R2 = 0x9B12;
L_057853:
    return;
}
