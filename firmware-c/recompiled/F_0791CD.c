// F_0791CD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0792B0();
u32 F_08FE15();
void F_0791CD(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t2, t54;
    s32 _rv;
    t2 = arg_0;
    s_4 = arg_1;
    s_3 = t2;
    R1 = 0x58EB;
    R2 = 0;
    if (far_read((s32)0x58EB + (s32)(s16)(arg_2)) != arg_1) goto L_0791F9;
    R1 = 0x58FB;
    R2 = 0;
    if (far_read((s32)0x58FB + (s32)(s16)(arg_2)) != arg_3) goto L_0791F9;
    return;
L_0791F9:
    far_write((s32)0x58EB + (s32)(s16)(arg_2), arg_1);
    far_write((s32)0x58FB + (s32)(s16)(arg_2), arg_3);
    R1 = 0x58FB;
    R2 = 0;
    if (arg_3 == 0x40) goto L_079219;
    goto L_07926D;
L_079219:
    far_write((s32)0x58EB + (s32)(s16)((u16)(arg_2 + 1)), 0xFFFF);
    far_write((s32)0x58EB + (s32)(s16)((u16)(arg_2 + 2)), 0xFFFF);
    far_write((s32)0x58EB + (s32)(s16)((u16)(arg_2 + 3)), 0xFFFF);
    far_write((s32)0x58FB + (s32)(s16)((u16)(arg_2 + 1)), 0xFFFF);
    far_write((s32)0x58FB + (s32)(s16)((u16)(arg_2 + 2)), 0xFFFF);
    far_write((s32)0x58FB + (s32)(s16)((u16)(arg_2 + 3)), 0xFFFF);
    R1 = 0x58FB;
    R2 = 0;
L_07926D:
    s_2 = 0;
L_07926F:
    if ((s16)arg_3 <= (s16)s_2) goto L_079296;
    t54 = (u16)((u16)((u16)(((s32)(s16)(s_2) >> 15)) + s_3) + (u16)((((s32)(s_2) + (s32)(s_4)) >> 16) & 1));
    s_6 = (u16)(s_2 + s_4);
    s_5 = t54;
    _rv = F_08FE15(s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    far_write((s32)0x590B + (s32)(s16)((u16)((u16)(arg_2 << 4) + s_2)), s_1);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x590B;
    R2 = 0;
    goto L_07926F;
L_079296:
    s_8 = g_58D9;
    s_7 = g_58DA;
    s_6 = 0x590B;
    s_5 = 0;
    F_0792B0(s_8, s_7, s_6, s_5);
    return;
}
