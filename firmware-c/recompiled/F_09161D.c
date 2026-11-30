// F_09161D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_09161D(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t10, t11, t12, t13, t4, t8;
    t4 = far_read((((s32)((((arg_1 & 0x3F) + ((u16)(arg_0 + 1) == 0)) & 0x3F)) << 16) + (s32)((u16)(arg_0 + 1))));
    s_2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    s_1 = t4;
    t8 = (u16)(arg_1 & 0x3F);
    t10 = arg_1;
    t11 = (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) + 1);
    t12 = (u16)(far_read((((s32)((((arg_1 & 0x3F) + ((u16)(arg_0 + 1) == 0)) & 0x3F)) << 16) + (s32)((u16)(arg_0 + 1)))) + (u16)((((s32)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)))) + (s32)(1)) >> 16) & 1));
    t13 = arg_0;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) + 1));
    far_write((((((s32)(t8) + (s32)(((u16)(t13 + 1) == 0))) & (s32)(0x3F)) << 16) + (s32)((u16)(t13 + 1))), t12);
    R1 = t10;
    R2 = t11;
    if (far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2))) <= 0x7F) goto L_09163E;
    R1 = 0;
    return;
L_09163E:
    R1 = far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(s_2)));
    return;
}
