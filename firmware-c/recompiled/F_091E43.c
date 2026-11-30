// F_091E43 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_091E43(u16 arg_0, u16 arg_1)
{
    u16 R2, t2;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 5) goto L_091E53;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != 0xE5) goto L_091E5D;
L_091E53:
    t2 = (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) ^ 0xE0);
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) ^ 0xE0));
    R2 = t2;
L_091E5D:
    return;
}
