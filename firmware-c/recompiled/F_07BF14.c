// F_07BF14 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07BF14(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t12, t13, t15;
    s_2 = 0;
L_07BF1A:
    if ((s16)s_2 > (s16)0x19) goto L_07BF2E;
    far_write((s32)0x53B9 + (s32)(s16)(s_2), 0);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x53B9;
    R2 = 0;
    goto L_07BF1A;
L_07BF2E:
    g_53B9 = 0x41;
    g_53BA = 0x3A;
    g_53BB = 0x5C;
    g_53BC = 0x44;
    g_53BD = 0x6F;
    g_53BE = 0x77;
    g_53BF = 0x6E;
    g_53C0 = 0x6C;
    g_53C1 = 0x6F;
    g_53C2 = 0x61;
    g_53C3 = 0x64;
    g_53C4 = 0x73;
    g_53C5 = 0x5C;
    s_2 = 0;
L_07BF7D:
    if ((s16)s_2 > (s16)0xB) goto L_07BFA3;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_07BF9F;
    t12 = arg_0;
    t13 = arg_1;
    t15 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t15;
    s_1 = far_read((((s32)((t13 & 0x3F)) << 16) + (s32)(t12)));
    far_write((s32)0x53B9 + (s32)(s16)((u16)(s_2 + 0xD)), s_1);
    R1 = 0x53B9;
    R2 = 0;
L_07BF9F:
    s_2 = (u16)(s_2 + 1);
    goto L_07BF7D;
L_07BFA3:
    return;
}
