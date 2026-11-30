// F_0902DC recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0902DC(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, t1, t14, t19, t2, t21, t22, t27, t28, t5, t6, t7, t8;
    if (far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2))) != 5) goto L_0902F1;
    t1 = arg_0;
    t2 = arg_1;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0xE5);
    arg_0 = (u16)(t1 + 1);
    arg_1 = (u16)(t2 + (u16)((((s32)(t1) + (s32)(1)) >> 16) & 1));
    R2 = 0xE5;
    goto L_0902FD;
L_0902F1:
    t5 = arg_3;
    t6 = far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2)));
    t7 = arg_0;
    t8 = arg_1;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2))));
    arg_0 = (u16)(t7 + 1);
    arg_1 = (u16)(t8 + (u16)((((s32)(t7) + (s32)(1)) >> 16) & 1));
    R1 = t5;
    R2 = t6;
L_0902FD:
    t14 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t14;
    s_1 = 1;
L_090305:
    if ((s16)s_1 > (s16)0xA) goto L_09031E;
    t19 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    t21 = arg_2;
    t22 = arg_3;
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t19;
    t27 = arg_0;
    t28 = arg_1;
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), far_read((((s32)((t22 & 0x3F)) << 16) + (s32)(t21))));
    arg_0 = (u16)(t27 + 1);
    arg_1 = (u16)(t28 + (u16)((((s32)(t27) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)(s_1 + 1);
    R1 = (u16)(t27 + 1);
    R2 = (u16)(t28 + (u16)((((s32)(t27) + (s32)(1)) >> 16) & 1));
    goto L_090305;
L_09031E:
    far_write((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)), 0);
    R1 = 0;
    R2 = 0;
    return;
}
