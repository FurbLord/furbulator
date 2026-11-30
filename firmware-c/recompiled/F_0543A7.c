// F_0543A7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0543A7(u16 arg_0)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    if (g_5AB4 > 0x1F) goto L_0543B7;
    s_4 = g_5AB4;
    goto L_0543B9;
L_0543B7:
    s_4 = 0x20;
L_0543B9:
    s_3 = 1;
    s_2 = 0;
L_0543BD:
    if (s_2 >= s_4) goto L_0543D6;
    s_1 = far_read((((s32)((u16)((((s32)(s_2) + (s32)(0x5A94)) >> 16) & 1)) << 16) + (s32)((u16)(s_2 + 0x5A94))));
    R1 = 0x5A94;
    R2 = 0;
    if (arg_0 != s_1) goto L_0543D2;
    s_3 = 0;
    goto L_0543D6;
L_0543D2:
    s_2 = (u16)(s_2 + 1);
    goto L_0543BD;
L_0543D6:
    if (s_3 == 0) goto L_0543F5;
    if (g_5AB4 > 0x1F) goto L_0543F5;
    far_write((((s32)((u16)((((s32)(g_5AB4) + (s32)(0x5A94)) >> 16) & 1)) << 16) + (s32)((u16)(g_5AB4 + 0x5A94))), arg_0);
    g_5AB4 = (u16)(g_5AB4 + 1);
    R1 = 0x5A94;
    R2 = 0;
L_0543F5:
    return;
}
