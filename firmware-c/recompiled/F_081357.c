// F_081357 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_081357(u16 arg_0, u16 arg_1)
{
    u16 R2, t12, t3;
L_08135A:
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_08137E;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) <= (s16)0x40) goto L_081377;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) > (s16)0x5A) goto L_081377;
    t3 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) + 0x20));
    R2 = t3;
L_081377:
    t12 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t12;
    goto L_08135A;
L_08137E:
    return;
}
