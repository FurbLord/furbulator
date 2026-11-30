// F_07939C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07939C(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R2, s_1, s_2, s_3, t20, t9;
    s_3 = 0x7300;
    s_2 = 0;
    io_703A = (u16)((u16)(io_703A & 0xFFF3) | (u16)((u16)(arg_3 & 3) << 2));
    s_1 = arg_0;
    R2 = 0x703A;
L_0793B7:
    if ((s16)arg_1 < (s16)s_1) goto L_0793C9;
    t9 = arg_2;
    far_write(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(s_2)) + (s32)((u16)((((s32)(s_1) + (s32)(s_3)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + s_3))), arg_2);
    s_1 = (u16)(s_1 + 1);
    R2 = t9;
    goto L_0793B7;
L_0793C9:
    t20 = (u16)(io_703A & 0xFFF3);
    io_703A = (u16)(io_703A & 0xFFF3);
    R2 = t20;
    return;
}
