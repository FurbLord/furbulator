// F_07BED1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07BED1(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t12, t13, t15;
    s_2 = 0;
L_07BED7:
    if ((s16)s_2 > (s16)0xC) goto L_07BEEB;
    far_write((s32)0x53AC + (s32)(s16)(s_2), 0);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x53AC;
    R2 = 0;
    goto L_07BED7;
L_07BEEB:
    s_2 = 0;
L_07BEED:
    if ((s16)s_2 > (s16)0xC) goto L_07BF12;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_07BF0E;
    t12 = arg_0;
    t13 = arg_1;
    t15 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t15;
    s_1 = far_read((((s32)((t13 & 0x3F)) << 16) + (s32)(t12)));
    far_write((s32)0x53AC + (s32)(s16)(s_2), s_1);
    R1 = 0x53AC;
    R2 = 0;
L_07BF0E:
    s_2 = (u16)(s_2 + 1);
    goto L_07BEED;
L_07BF12:
    return;
}
