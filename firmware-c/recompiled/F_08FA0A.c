// F_08FA0A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0848AC();
void F_08E8D3();
void F_090624();
void F_090628();
void F_08FA0A(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t12, t3, t5, t9;
    s32 _rv;
    F_090624();
    t1 = arg_2;
    s_9 = arg_1;
    s_8 = t1;
    t3 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(4)) >> 16) & 1));
    s_7 = (u16)(arg_1 + 4);
    s_6 = t3;
    t5 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(6)) >> 16) & 1));
    s_5 = (u16)(arg_1 + 6);
    s_4 = t5;
    s_3 = arg_0;
    F_08E8D3(s_9, s_8, s_7, s_6, s_5, s_4, s_3);
    s_3 = arg_0;
    _rv = F_0848AC(s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t9 = (u16)((u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(2)) >> 16) & 1)) & 0x3F);
    t12 = (u16)(arg_1 + 2);
    far_write((((((s32)(arg_2) + (s32)((u16)((((s32)(arg_1) + (s32)(2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(arg_1 + 2))), R1);
    far_write((((((s32)(t9) + (s32)(((u16)(t12 + 1) == 0))) & (s32)(0x3F)) << 16) + (s32)((u16)(t12 + 1))), R2);
    F_090628();
    R1 = 0;
    return;
}
