// F_075C6F recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075C6F(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t11, t12, t14, t33, t34, t35, t4, t40, t42, t46, t47, t5, t7, t8;
    s_4 = 0xC6B3;
    s_3 = 9;
    if (!(((s32)(s16)(arg_0) < 0))) goto L_075C87;
    arg_0 = (u16)((u16)~arg_0 + 1);
    t4 = arg_1;
    t5 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), 0x2D);
    arg_1 = (u16)(t4 + 1);
    arg_2 = (u16)(t5 + (u16)((((s32)(t4) + (s32)(1)) >> 16) & 1));
    R2 = 0x2D;
    goto L_075C90;
L_075C87:
    t7 = arg_1;
    t8 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), 0x20);
    arg_1 = (u16)(t7 + 1);
    arg_2 = (u16)(t8 + (u16)((((s32)(t7) + (s32)(1)) >> 16) & 1));
    R2 = 0x20;
L_075C90:
    t11 = s_4;
    t12 = s_3;
    t14 = (u16)(s_3 + (u16)((((s32)(s_4) + (s32)(1)) >> 16) & 1));
    s_4 = (u16)(s_4 + 1);
    s_3 = t14;
    s_2 = far_read((((s32)((t12 & 0x3F)) << 16) + (s32)(t11)));
    R1 = t11;
    R2 = t12;
    if (s_2 == 0) goto L_075CBD;
    s_1 = 0x30;
L_075CA0:
    if (arg_0 < s_2) goto L_075CAB;
    s_1 = (u16)(s_1 + 1);
    arg_0 = (u16)(arg_0 - s_2);
    goto L_075CA0;
L_075CAB:
    if (arg_3 != 0) goto L_075CB1;
    if (s_1 == 0x30) goto L_075CBC;
L_075CB1:
    arg_3 = 1;
    t33 = s_1;
    t34 = arg_1;
    t35 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), s_1);
    arg_1 = (u16)(t34 + 1);
    arg_2 = (u16)(t35 + (u16)((((s32)(t34) + (s32)(1)) >> 16) & 1));
    R2 = t33;
L_075CBC:
    goto L_075C90;
L_075CBD:
    t40 = arg_1;
    t42 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), (u16)(arg_0 + 0x30));
    arg_1 = (u16)(t40 + 1);
    arg_2 = (u16)(t42 + (u16)((((s32)(t40) + (s32)(1)) >> 16) & 1));
    t46 = arg_1;
    t47 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), 0);
    arg_1 = (u16)(t46 + 1);
    arg_2 = (u16)(t47 + (u16)((((s32)(t46) + (s32)(1)) >> 16) & 1));
    R2 = 0;
    return;
}
