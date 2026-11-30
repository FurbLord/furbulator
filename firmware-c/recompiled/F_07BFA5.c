// F_07BFA5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_069924();
u32 F_08FC17();
u32 F_091EFB();
void F_07BFA5(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_10, s_11, s_12, s_13, s_2, s_3, s_4, s_5, s_6, s_7, s_8, s_9, t1, t14, t19, t23;
    s32 _rv;
    t1 = arg_1;
    s_9 = arg_0;
    s_8 = t1;
    R1 = F_069924(s_9, s_8);
    s_7 = R1;
    if (s_7 != 0xFFFF) goto L_07BFBA;
    goto L_07C014;
L_07BFBA:
    s_6 = 0;
L_07BFBC:
    if ((s16)s_6 > (s16)0x19) goto L_07BFD0;
    far_write((s32)0x53B9 + (s32)(s16)(s_6), 0);
    s_6 = (u16)(s_6 + 1);
    R1 = 0x53B9;
    R2 = 0;
    goto L_07BFBC;
L_07BFD0:
    s_6 = 0;
L_07BFD2:
    if ((s16)s_6 > (s16)0x19) goto L_07C014;
    t14 = s_6;
    s_4 = (u16)(((s32)(s16)(s_6) >> 15));
    s_3 = t14;
    s_2 = 0xAA78;
    s_1 = 9;
    t19 = s_7;
    s_10 = (u16)(((s32)(s16)(s_7) >> 15));
    s_11 = t19;
    s_12 = 0;
    s_13 = 0x31;
    _rv = F_091EFB(s_13, s_12, s_11, s_10); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t23 = (u16)((u16)((u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1)) + s_4) + (u16)((((s32)((u16)(R1 + s_2)) + (s32)(s_3)) >> 16) & 1));
    s_9 = (u16)((u16)(R1 + s_2) + s_3);
    s_8 = t23;
    _rv = F_08FC17(s_9, s_8); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_5 = R1;
    if (s_5 == 0) goto L_07C00F;
    far_write((s32)0x53B9 + (s32)(s16)(s_6), s_5);
    R1 = 0x53B9;
    R2 = 0;
L_07C00F:
    s_6 = (u16)(s_6 + 1);
    goto L_07BFD2;
L_07C014:
    return;
}
