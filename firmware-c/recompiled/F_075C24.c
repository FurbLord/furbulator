// F_075C24 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_075C24(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t2, t24, t25, t26, t3, t31, t33, t37, t38, t5;
    s_4 = 0xC6B3;
    s_3 = 9;
L_075C2D:
    t2 = s_4;
    t3 = s_3;
    t5 = (u16)(s_3 + (u16)((((s32)(s_4) + (s32)(1)) >> 16) & 1));
    s_4 = (u16)(s_4 + 1);
    s_3 = t5;
    s_2 = far_read((((s32)((t3 & 0x3F)) << 16) + (s32)(t2)));
    R1 = t2;
    R2 = t3;
    if (s_2 == 0) goto L_075C5A;
    s_1 = 0x30;
L_075C3D:
    if (arg_0 < s_2) goto L_075C48;
    s_1 = (u16)(s_1 + 1);
    arg_0 = (u16)(arg_0 - s_2);
    goto L_075C3D;
L_075C48:
    if (arg_3 != 0) goto L_075C4E;
    if (s_1 == 0x30) goto L_075C59;
L_075C4E:
    arg_3 = 1;
    t24 = s_1;
    t25 = arg_1;
    t26 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), s_1);
    arg_1 = (u16)(t25 + 1);
    arg_2 = (u16)(t26 + (u16)((((s32)(t25) + (s32)(1)) >> 16) & 1));
    R2 = t24;
L_075C59:
    goto L_075C2D;
L_075C5A:
    t31 = arg_1;
    t33 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), (u16)(arg_0 + 0x30));
    arg_1 = (u16)(t31 + 1);
    arg_2 = (u16)(t33 + (u16)((((s32)(t31) + (s32)(1)) >> 16) & 1));
    t37 = arg_1;
    t38 = arg_2;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), 0);
    arg_1 = (u16)(t37 + 1);
    arg_2 = (u16)(t38 + (u16)((((s32)(t37) + (s32)(1)) >> 16) & 1));
    R2 = 0;
    return;
}
