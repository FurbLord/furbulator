// F_075DCB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075DCB(u16 arg_0, u16 arg_1)
{
    u16 R2, t2;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) <= (s16)0x60) goto L_075DE6;
    if ((s16)far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) > (s16)0x7A) goto L_075DE6;
    t2 = (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) & 0xFFDF);
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) & 0xFFDF));
    R2 = t2;
L_075DE6:
    return;
}
