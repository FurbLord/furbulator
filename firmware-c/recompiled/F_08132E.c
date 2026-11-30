// F_08132E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08132E(u16 arg_0, u16 arg_1)
{
    u16 R2, t12, t3;
L_081331:
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_081355;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) <= (s16)0x60) goto L_08134E;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) > (s16)0x7A) goto L_08134E;
    t3 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) + 0xFFE0));
    R2 = t3;
L_08134E:
    t12 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t12;
    goto L_081331;
L_081355:
    return;
}
