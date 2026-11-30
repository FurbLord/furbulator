// F_075DE7 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075DE7(u16 arg_0, u16 arg_1)
{
    u16 R2, t2;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) <= (s16)0x40) goto L_075E01;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) > (s16)0x5A) goto L_075E01;
    t2 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) | 0x20));
    R2 = t2;
L_075E01:
    return;
}
