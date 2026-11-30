// F_08450C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08450C(u16 arg_0, u16 arg_1)
{
    u16 R2, s_1, t3;
    if (far_read((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 1)))) != 0x3A) goto L_08452F;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) <= (s16)0x60) goto L_08452F;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) > (s16)0x7A) goto L_08452F;
    t3 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) + 0xFFE0));
    R2 = t3;
L_08452F:
    s_1 = 0;
L_084531:
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) == 0) goto L_084556;
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) != 0x2F) goto L_084552;
    far_write(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0))), 0x5C);
    R2 = 0x5C;
L_084552:
    s_1 = (u16)(s_1 + 1);
    goto L_084531;
L_084556:
    return;
}
