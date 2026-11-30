// F_08F814 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_050CCE();
void F_08F814(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, t0, t3;
    s32 _rv;
    _rv = F_050CCE(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t0 = (u16)(arg_1 & 0x3F);
    t3 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), R1);
    far_write((((((s32)(t0) + (s32)(((u16)(t3 + 1) == 0))) & (s32)(0x3F)) << 16) + (s32)((u16)(t3 + 1))), R2);
    far_write((((((s32)(arg_1) + (s32)((u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_0 + 2))), 0x200);
    R2 = 0x200;
    return;
}
