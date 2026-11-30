// F_054349 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_054349(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2;
    s_2 = (u16)(far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(5)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 5)))) + arg_0);
    if (arg_0 == 0) goto L_05436B;
    if (arg_0 == 1) goto L_05436B;
    if (arg_0 == 4) goto L_05436B;
    if (arg_0 == 5) goto L_05436B;
    if (arg_0 == 2) goto L_054397;
    if (arg_0 == 6) goto L_054397;
    goto L_0543A3;
L_05436B:
    s_1 = *(u16*)(((s_2 >> 1) + 0x2080));
    R1 = 0x2080;
    R2 = 0;
    if ((u16)(arg_0 & 1) == 0) goto L_054383;
    s_1 = (u16)((u16)(s_1 & 0xFF) | (u16)((u16)(arg_1 << 4) << 4));
    goto L_05438B;
L_054383:
    s_1 = (u16)((u16)(arg_1 & 0xFF) | (u16)(s_1 & 0xFF00));
L_05438B:
    *(u16*)(((s_2 >> 1) + 0x2080)) = s_1;
    R1 = 0x2080;
    R2 = 0;
    goto L_0543A5;
L_054397:
    *(u16*)(((s_2 >> 1) + 0x2080)) = arg_1;
    R1 = 0x2080;
    R2 = 0;
    goto L_0543A5;
L_0543A3:
    goto L_0543A3;
L_0543A5:
    return;
}
