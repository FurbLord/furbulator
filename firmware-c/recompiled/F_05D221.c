// F_05D221 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D221(u16 arg_0)
{
    u16 R1, R2;
    far_write((s32)0x538D + (s32)(s16)(g_538C), arg_0);
    g_538C = (u16)(g_538C + 1);
    R1 = 0x538D;
    R2 = 0;
    if ((s16)g_538C <= (s16)7) goto L_05D248;
    g_538C = 7;
L_05D248:
    return ((u32)R2 << 16) | R1;
}
