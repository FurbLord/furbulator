// F_084308 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_084308(u16 arg_0, u16 arg_1)
{
    u16 R2, s_1;
    if (g_04A3 == 0) goto L_08433A;
    s_1 = 0;
L_084314:
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) == 0) goto L_08433A;
    if (far_read(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0)))) != 0xFF) goto L_084336;
    far_write(((((((s32)((u16)(((s32)(s16)(s_1) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(s_1) + (s32)(arg_0)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_1 + arg_0))), 0x5C);
    R2 = 0x5C;
L_084336:
    s_1 = (u16)(s_1 + 1);
    goto L_084314;
L_08433A:
    return;
}
