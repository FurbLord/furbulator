// F_0787E8 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0787E8(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t12, t13, t15;
    s_2 = 0;
L_0787EE:
    if ((s16)s_2 > (s16)0x19) goto L_078802;
    far_write((s32)0x5483 + (s32)(s16)(s_2), 0);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x5483;
    R2 = 0;
    goto L_0787EE;
L_078802:
    g_5483 = 0x41;
    g_5484 = 0x3A;
    g_5485 = 0x5C;
    g_5486 = 0x44;
    g_5487 = 0x6F;
    g_5488 = 0x77;
    g_5489 = 0x6E;
    g_548A = 0x6C;
    g_548B = 0x6F;
    g_548C = 0x61;
    g_548D = 0x64;
    g_548E = 0x73;
    g_548F = 0x5C;
    s_2 = 0;
L_078851:
    if ((s16)s_2 > (s16)0xB) goto L_078877;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_078873;
    t12 = arg_0;
    t13 = arg_1;
    t15 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t15;
    s_1 = far_read((((s32)((t13 & 0x3F)) << 16) + (s32)(t12)));
    far_write((s32)0x5483 + (s32)(s16)((u16)(s_2 + 0xD)), s_1);
    R1 = 0x5483;
    R2 = 0;
L_078873:
    s_2 = (u16)(s_2 + 1);
    goto L_078851;
L_078877:
    return;
}
