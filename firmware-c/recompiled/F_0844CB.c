// F_0844CB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0844CB(u16 arg_0, u16 arg_1)
{
    u16 R1, s_1, s_2;
    s_2 = 0;
    s_1 = 0;
L_0844D2:
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) == 0) goto L_084500;
    if ((u16)(far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) & 0xFF80) == 0) goto L_0844F9;
    s_2 = (u16)(s_2 + 3);
    if ((u16)(g_403B & 0x8000) != 0) goto L_0844FC;
    s_1 = (u16)(s_1 + 1);
    goto L_0844FC;
L_0844F9:
    s_2 = (u16)(s_2 + 1);
L_0844FC:
    s_1 = (u16)(s_1 + 1);
    goto L_0844D2;
L_084500:
    if ((s16)s_2 <= (s16)0xFF) goto L_084508;
    R1 = 0xFF9C;
    return R1;
L_084508:
    R1 = (u16)(s_2 + 1);
    return R1;
}
