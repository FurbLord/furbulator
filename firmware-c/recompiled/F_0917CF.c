// F_0917CF recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091F64();
u32 F_091F6E();
u16 F_0917CF(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, R3, R4, s_2, s_3, s_4, s_5, t1, t4;
    s32 _rv;
    R1 = arg_1;
    R2 = (u16)(arg_1 & 0x8000);
    if ((u16)(arg_1 & 0x8000) == 0x8000) goto L_091800;
    s_2 = (u16)((u16)(R1 & 0x7F) | 0x80);
    R3 = (u16)(R1 & 0x7F80);
    if ((u16)(R1 & 0x7F80) > 0x4700) goto L_0917FD;
    if (R3 < 0x3F80) goto L_091800;
    R2 = s_2;
    R4 = (u16)(((s32)(s16)((u16)((u16)~R3 + 0x4B01)) >> 7));
    if (((s32)(s16)((u16)(((s32)(s16)((u16)((u16)~R3 + 0x4B01)) >> 7))) < 0)) goto L_0917F5;
    s_3 = R4;
    t1 = arg_0;
    s_4 = R2;
    s_5 = t1;
    _rv = F_091F6E(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_091801;
L_0917F5:
    s_3 = (u16)((u16)~R4 + 1);
    t4 = arg_0;
    s_4 = R2;
    s_5 = t4;
    _rv = F_091F64(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_091801;
L_0917FD:
    R1 = 0xFFFF;
    goto L_091801;
L_091800:
    R1 = 0;
L_091801:
    return R1;
}
