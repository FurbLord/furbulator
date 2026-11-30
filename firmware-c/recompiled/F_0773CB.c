// F_0773CB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0773CB(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R2, s_1, t3;
    s_1 = 0;
L_0773D1:
    if (arg_3 <= s_1) goto L_0773E0;
    t3 = arg_2;
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0))), arg_2);
    s_1 = (u16)(s_1 + 1);
    R2 = t3;
    goto L_0773D1;
L_0773E0:
    return;
}
