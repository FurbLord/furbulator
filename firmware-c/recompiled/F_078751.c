// F_078751 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_08FC17();
void F_078751(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, t11, t23;
    s32 _rv;
    s_2 = 0;
L_078757:
    if ((s16)s_2 > (s16)0x19) goto L_07876B;
    far_write((s32)0x5469 + (s32)(s16)(s_2), 0);
    s_2 = (u16)(s_2 + 1);
    R1 = 0x5469;
    R2 = 0;
    goto L_078757;
L_07876B:
    g_5469 = 0x41;
    g_546A = 0x3A;
    g_546B = 0x5C;
    g_546C = 0x44;
    g_546D = 0x6F;
    g_546E = 0x77;
    g_546F = 0x6E;
    g_5470 = 0x6C;
    g_5471 = 0x6F;
    g_5472 = 0x61;
    g_5473 = 0x64;
    g_5474 = 0x73;
    g_5475 = 0x5C;
    s_2 = 0;
L_0787BA:
    if ((s16)s_2 > (s16)0xB) goto L_0787E6;
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) == 0) goto L_0787E2;
    t11 = arg_1;
    s_4 = arg_0;
    s_3 = t11;
    _rv = F_08FC17(s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    far_write((s32)0x5469 + (s32)(s16)((u16)(s_2 + 0xD)), s_1);
    t23 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t23;
    R1 = 0x5469;
    R2 = 0;
L_0787E2:
    s_2 = (u16)(s_2 + 1);
    goto L_0787BA;
L_0787E6:
    return;
}
