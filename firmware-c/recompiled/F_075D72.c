// F_075D72 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075D72(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, t10, t16, t17, t19, t2, t28, t29, t3, t30, t5;
L_075D76:
    t2 = arg_0;
    t3 = arg_1;
    t5 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t5;
    R1 = t2;
    R2 = t3;
    if (far_read((((s32)((t3 & 0x3F)) << 16) + (s32)(t2))) == 0) goto L_075D83;
    goto L_075D76;
L_075D83:
    t10 = (u16)((u16)(arg_1 + 0xFFFF) + (u16)((((s32)(arg_0) + (s32)(0xFFFF)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 0xFFFF);
    arg_1 = t10;
L_075D89:
    t16 = arg_2;
    t17 = arg_3;
    t19 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t19;
    s_1 = far_read((((s32)((t17 & 0x3F)) << 16) + (s32)(t16)));
    R1 = t16;
    R2 = t17;
    if (s_1 == 0) goto L_075DA1;
    t28 = s_1;
    t29 = arg_0;
    t30 = arg_1;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), s_1);
    arg_0 = (u16)(t29 + 1);
    arg_1 = (u16)(t30 + (u16)((((s32)(t29) + (s32)(1)) >> 16) & 1));
    R2 = t28;
    goto L_075D89;
L_075DA1:
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0);
    R2 = 0;
    return;
}
