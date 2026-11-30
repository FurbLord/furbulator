// F_091513 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_091513(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R2, t12, t21, t3;
    if (((s32)(s16)(arg_2) < 0)) goto L_091529;
    if ((s16)arg_2 > (s16)4) goto L_091529;
    t3 = arg_3;
    far_write((((((((s32)((u16)(((s32)(s16)(arg_2) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)(arg_2) + (s32)(arg_0)) >> 16) & 1))) + (s32)((u16)((((s32)((u16)(arg_2 + arg_0)) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)((u16)(arg_2 + arg_0) + 1))), arg_3);
    R2 = t3;
    goto L_091550;
L_091529:
    if ((s16)arg_2 <= (s16)4) goto L_09153D;
    if ((s16)arg_2 > (s16)0xA) goto L_09153D;
    t12 = arg_3;
    far_write((((((((s32)((u16)(((s32)(s16)((u16)(arg_2 + 0xFFFB)) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)((u16)(arg_2 + 0xFFFB)) + (s32)(arg_0)) >> 16) & 1))) + (s32)((u16)((((s32)((u16)((u16)(arg_2 + 0xFFFB) + arg_0)) + (s32)(9)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)((u16)((u16)(arg_2 + 0xFFFB) + arg_0) + 9))), arg_3);
    R2 = t12;
    goto L_091550;
L_09153D:
    if ((s16)arg_2 <= (s16)0xA) goto L_091550;
    if ((s16)arg_2 > (s16)0xC) goto L_091550;
    t21 = arg_3;
    far_write((((((((s32)((u16)(((s32)(s16)((u16)(arg_2 + 0xFFF5)) >> 15))) + (s32)(arg_1)) + (s32)((u16)((((s32)((u16)(arg_2 + 0xFFF5)) + (s32)(arg_0)) >> 16) & 1))) + (s32)((u16)((((s32)((u16)((u16)(arg_2 + 0xFFF5) + arg_0)) + (s32)(0x10)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)((u16)((u16)(arg_2 + 0xFFF5) + arg_0) + 0x10))), arg_3);
    R2 = t21;
L_091550:
    return;
}
