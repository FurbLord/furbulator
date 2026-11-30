// F_080BC1 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_082882();
u32 F_08FE84();
u16 F_080BC1(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, s_8, t11, t19, t20;
    s32 _rv;
    s_4 = 0;
    s_3 = 0;
    s_6 = 0xA;
    s_5 = 0;
    F_082882(s_6, s_5);
    s_2 = 0;
L_080BD5:
    if ((s16)s_2 <= (s16)0x31) goto L_080BDA;
    goto L_080C20;
L_080BDA:
    io_7961 = (u16)(io_7961 & 0xFFF8);
    io_7961 = (u16)(io_7961 | 0x40);
    s_6 = 0xA;
    s_5 = 0;
    F_082882(s_6, s_5);
L_080BFC:
    if ((u16)(io_7961 & 0x30) == 0) goto L_080C05;
    goto L_080BFC;
L_080C05:
    if ((u16)(io_7961 & 0x80) != 0) goto L_080C0F;
    goto L_080C05;
L_080C0F:
    s_1 = io_7962;
    t11 = (u16)(s_3 + (u16)((((s32)(s_1) + (s32)(s_4)) >> 16) & 1));
    s_4 = (u16)(s_1 + s_4);
    s_3 = t11;
    s_2 = (u16)(s_2 + 1);
    goto L_080BD5;
L_080C20:
    t19 = s_4;
    t20 = s_3;
    s_5 = 0;
    s_6 = 0x32;
    s_7 = t20;
    s_8 = t19;
    _rv = F_08FE84(s_8, s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    R1 = s_1;
    return R1;
}
