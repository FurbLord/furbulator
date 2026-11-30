// F_07B260 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07B260(void)
{
    u16 s_1, s_10, s_11, s_12, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t45, t51, t58, t65, t9;
    s_12 = 0;
    t1 = g_4FB0;
    s_11 = (u16)(g_4FAF & 0x80);
    if ((u16)(t1 & 8) != 0) goto L_07B274;
    if (s_11 == 0) goto L_07B277;
L_07B274:
    s_12 = (u16)(s_12 | 1);
L_07B277:
    t9 = g_4FB0;
    s_10 = (u16)(g_4FAF & 0xC000);
    if ((u16)(t9 & 1) != 0) goto L_07B285;
    if (s_10 == 0) goto L_07B288;
L_07B285:
    s_12 = (u16)(s_12 | 2);
L_07B288:
    s_9 = (u16)(g_4FAF & 0x40);
    if (0) goto L_07B295;
    if (s_9 == 0) goto L_07B298;
L_07B295:
    s_12 = (u16)(s_12 | 4);
L_07B298:
    s_8 = (u16)(g_4FAF & 4);
    if (0) goto L_07B2A4;
    if (s_8 == 0) goto L_07B2A7;
L_07B2A4:
    s_12 = (u16)(s_12 | 8);
L_07B2A7:
    s_7 = (u16)(g_4FAF & 2);
    if (0) goto L_07B2B3;
    if (s_7 == 0) goto L_07B2B6;
L_07B2B3:
    s_12 = (u16)(s_12 | 0x10);
L_07B2B6:
    s_6 = (u16)(g_4FAF & 8);
    if (0) goto L_07B2C2;
    if (s_6 == 0) goto L_07B2C5;
L_07B2C2:
    s_12 = (u16)(s_12 | 0x20);
L_07B2C5:
    s_5 = (u16)(g_4FAF & 0x10);
    if (0) goto L_07B2D1;
    if (s_5 == 0) goto L_07B2D4;
L_07B2D1:
    s_12 = (u16)(s_12 | 0x40);
L_07B2D4:
    t45 = g_4FB0;
    s_4 = 0;
    if ((u16)(t45 & 0x700) != 0) goto L_07B2E8;
    if (s_4 != 0) goto L_07B2E8;
    if (g_4FB2 == 0) goto L_07B2EB;
L_07B2E8:
    s_12 = (u16)(s_12 | 0x80);
L_07B2EB:
    t51 = g_4FB0;
    s_3 = (u16)(g_4FAF & 0x100);
    if ((u16)(t51 & 0x16) != 0) goto L_07B2F9;
    if (s_3 == 0) goto L_07B2FC;
L_07B2F9:
    s_12 = (u16)(s_12 | 0x100);
L_07B2FC:
    t58 = g_4FB0;
    s_2 = (u16)(g_4FAF & 0x1A00);
    if ((u16)(t58 & 0x20) != 0) goto L_07B30A;
    if (s_2 == 0) goto L_07B30D;
L_07B30A:
    s_12 = (u16)(s_12 | 0x200);
L_07B30D:
    t65 = g_4FAE;
    s_1 = (u16)(g_4FAD & 0x100);
    if ((u16)(t65 & 6) != 0) goto L_07B31B;
    if (s_1 == 0) goto L_07B31E;
L_07B31B:
    s_12 = (u16)(s_12 | 0x100);
L_07B31E:
    g_4E88 = s_12;
    return;
}
