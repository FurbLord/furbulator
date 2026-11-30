// F_07F756 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F384();
void F_07F394();
u16 F_07F44A();
u16 F_07F4EB();
u16 F_07F510();
u32 F_08E0EC();
void F_08E10A();
u32 F_07F756(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t16, t3;
    s32 _rv;
    s_4 = 0;
    t3 = s_4;
    s_4 = (u16)(s_4 + 1);
    s_3 = far_read((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t3) >> 4))) >> 12))) + (s32)((u16)((((s32)(t3) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t3 + 0x562D))));
    F_08E10A();
    F_07F384();
    R1 = 0x562D;
L_07F770:
    if ((u16)(io_7945 & 0x10) == 0) goto L_07F779;
    goto L_07F770;
L_07F779:
    s_5 = s_3;
    R1 = F_07F510(s_5);
    s_2 = R1;
    s_6 = s_2;
    s_5 = s_2;
    R1 = F_07F44A(s_6, s_5);
    s_1 = 0;
L_07F78F:
    if ((s16)s_1 >= (s16)(u16)(s_3 + 0xFFFF)) goto L_07F7B8;
    t16 = s_4;
    s_4 = (u16)(s_4 + 1);
    s_5 = far_read((((((s32)((u16)(((s32)(s16)((u16)(((s32)(s16)(t16) >> 4))) >> 12))) + (s32)((u16)((((s32)(t16) + (s32)(0x562D)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(t16 + 0x562D))));
    R1 = F_07F510(s_5);
    s_6 = R1;
    s_5 = s_2;
    R1 = F_07F44A(s_6, s_5);
    s_1 = (u16)(s_1 + 1);
    goto L_07F78F;
L_07F7B8:
    if ((s16)s_2 <= (s16)1) goto L_07F7BD;
    R1 = F_07F4EB();
L_07F7BD:
    F_07F394();
    _rv = F_08E0EC(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    R1 = s_2;
    return ((u32)R2 << 16) | R1;
}
