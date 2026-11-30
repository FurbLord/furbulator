// F_054308 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_054308(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    s_2 = (u16)(far_read((((((s32)(g_5A8D) + (s32)((u16)((((s32)(g_5A8C) + (s32)(5)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(g_5A8C + 5)))) + arg_0);
    s_1 = *(u16*)(((s_2 >> 1) + 0x2080));
    R1 = 0x2080;
    R2 = 0;
    if (arg_0 == 0) goto L_054335;
    if (arg_0 == 1) goto L_054335;
    if (arg_0 == 4) goto L_054335;
    if (arg_0 == 5) goto L_054335;
    if (arg_0 == 2) goto L_054343;
    if (arg_0 == 6) goto L_054343;
    goto L_054344;
L_054335:
    if ((u16)(arg_0 & 1) == 0) goto L_05433E;
    s_1 = ((s_1 >> 4) >> 4);
    goto L_054342;
L_05433E:
    s_1 = (u16)(s_1 & 0xFF);
L_054342:
    goto L_054346;
L_054343:
    goto L_054346;
L_054344:
    goto L_054344;
L_054346:
    R1 = s_1;
    return R1;
}
