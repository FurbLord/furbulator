// F_05E3EB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_05E3EB(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, t12;
    s_2 = 0;
L_05E3F1:
    if ((s16)s_2 > (s16)7) goto L_05E412;
    s_1 = far_read(((((((s32)((u16)(((s32)(s16)(s_2) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_2) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + arg_0))));
    t12 = arg_2;
    arg_2 = (u16)(arg_2 + 1);
    far_write((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t12) >> 4))) >> 12))) + (s32)((u16)((((s32)(t12) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t12 + 0x562D))), s_1);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x562D;
    R2 = 0;
    goto L_05E3F1;
L_05E412:
    R1 = arg_2;
    return R1;
}
