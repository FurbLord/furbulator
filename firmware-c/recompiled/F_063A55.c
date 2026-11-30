// F_063A55 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091EFB();
void F_063A55(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t2, t8, t9;
    s32 _rv;
    s_4 = 0;
L_063A5B:
    if ((s16)s_4 > (s16)0x1F) goto L_063A7D;
    s_3 = 0;
    s_2 = 0x50FA;
    s_1 = 0;
    t2 = s_4;
    s_5 = (u16)(((s32)(s16)(s_4) >> 15));
    s_6 = t2;
    s_7 = 0;
    s_8 = 7;
    _rv = F_091EFB(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t8 = (u16)(R1 + s_2);
    t9 = (u16)((u16)(R2 + s_1) + (u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1));
    far_write(((((((s32)(R2) + (s32)(s_1)) + (s32)((u16)((((s32)(R1) + (s32)(s_2)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(R1 + s_2))), s_3);
    s_4 = (u16)(s_4 + 1);
    R1 = t8;
    R2 = t9;
    goto L_063A5B;
L_063A7D:
    return;
}
