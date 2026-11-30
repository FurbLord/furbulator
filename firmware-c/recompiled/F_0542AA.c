// F_0542AA recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0542AA(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2;
    s_2 = (u16)(far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(5)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 5)))) + arg_0);
    if (arg_0 == 0) goto L_0542CC;
    if (arg_0 == 1) goto L_0542CC;
    if (arg_0 == 4) goto L_0542CC;
    if (arg_0 == 5) goto L_0542CC;
    if (arg_0 == 2) goto L_0542F8;
    if (arg_0 == 6) goto L_0542F8;
    goto L_054304;
L_0542CC:
    s_1 = *(u16*)(((s_2 >> 1) + 0x1840));
    R1 = 0x1840;
    R2 = 0;
    if ((u16)(arg_0 & 1) == 0) goto L_0542E4;
    s_1 = (u16)((u16)(s_1 & 0xFF) | (u16)((u16)(arg_1 << 4) << 4));
    goto L_0542EC;
L_0542E4:
    s_1 = (u16)((u16)(arg_1 & 0xFF) | (u16)(s_1 & 0xFF00));
L_0542EC:
    *(u16*)(((s_2 >> 1) + 0x1840)) = s_1;
    R1 = 0x1840;
    R2 = 0;
    goto L_054306;
L_0542F8:
    *(u16*)(((s_2 >> 1) + 0x1840)) = arg_1;
    R1 = 0x1840;
    R2 = 0;
    goto L_054306;
L_054304:
    goto L_054304;
L_054306:
    return;
}
