// F_075D4F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075D4F(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, t14, t15, t16, t2, t3, t5;
L_075D53:
    t2 = arg_2;
    t3 = arg_3;
    t5 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t5;
    s_1 = far_read((((s32)((t3 & 0x3F)) << 16) + (s32)(t2)));
    R1 = t2;
    R2 = t3;
    if (s_1 == 0) goto L_075D6B;
    t14 = s_1;
    t15 = arg_0;
    t16 = arg_1;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), s_1);
    arg_0 = (u16)(t15 + 1);
    arg_1 = (u16)(t16 + (u16)((((s32)(t15) + (s32)(1)) >> 16) & 1));
    R2 = t14;
    goto L_075D53;
L_075D6B:
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0);
    R2 = 0;
    return;
}
