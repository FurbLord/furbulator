// F_08FC84 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC29();
void F_08FC84(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, t1, t2, t5;
    s32 _rv;
    t1 = arg_1;
    s_2 = arg_0;
    s_1 = t1;
    _rv = F_08FC29(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t2 = (u16)(arg_3 & 0x3F);
    t5 = arg_2;
    far_write((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2)), R1);
    far_write((((((s32)(t2) + (s32)(((u16)(t5 + 1) == 0))) & (s32)(0x3F)) << 16) + (s32)((u16)(t5 + 1))), R2);
    return;
}
