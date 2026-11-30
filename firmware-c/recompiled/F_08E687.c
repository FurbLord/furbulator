// F_08E687 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_0901D2();
void F_090624();
void F_090628();
u32 F_091B7C();
void F_08E687(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4;
    s32 _rv;
    F_090624();
    s_3 = 0;
L_08E68F:
    if (s_3 > 7) goto L_08E6BE;
    s_4 = s_3;
    _rv = F_091B7C(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    if (far_read((((s32)((R2 & 0x3F)) << 16) + (s32)(R1))) == 0) goto L_08E6BA;
    if ((u16)(far_read((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(0xE)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 0xE)))) & 0x10) != 0) goto L_08E6BA;
    if ((u16)(far_read((((((s32)(s_1) + (s32)((u16)((((s32)(s_2) + (s32)(0x25)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_2 + 0x25)))) & 1) != 0) goto L_08E6BA;
    s_4 = s_3;
    _rv = F_0901D2(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_08E6BA:
    s_3 = (u16)(s_3 + 1);
    goto L_08E68F;
L_08E6BE:
    F_090628();
    return;
}
