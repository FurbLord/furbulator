// F_0914D4 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_091F64();
u32 F_091F6E();
u16 F_0914D4(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, R3, R4, s_1, s_2, s_3, s_4, s_5, t1, t2, t5, t8;
    s32 _rv;
    t1 = arg_1;
    t2 = (u16)(arg_1 & 0x8000);
    s_1 = (u16)(arg_1 & 0x8000);
    s_2 = (u16)((u16)(t1 & 0x7F) | 0x80);
    R1 = t1;
    R2 = t2;
    R3 = (u16)(t1 & 0x7F80);
    if ((u16)(t1 & 0x7F80) > 0x4680) goto L_091505;
    if (R3 < 0x3F80) goto L_09150F;
    R2 = s_2;
    R4 = (u16)(((s32)(s16)((u16)((u16)~R3 + 0x4B01)) >> 7));
    if (((s32)(s16)((u16)(((s32)(s16)((u16)((u16)~R3 + 0x4B01)) >> 7))) < 0)) goto L_0914F8;
    s_3 = R4;
    t5 = arg_0;
    s_4 = R2;
    s_5 = t5;
    _rv = F_091F6E(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    goto L_0914FF;
L_0914F8:
    s_3 = (u16)((u16)~R4 + 1);
    t8 = arg_0;
    s_4 = R2;
    s_5 = t8;
    _rv = F_091F64(s_5, s_4, s_3); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
L_0914FF:
    if (s_1 != 0x8000) goto L_091510;
    R1 = (u16)((u16)~R1 + 1);
    goto L_091510;
L_091505:
    if (s_1 == 0x8000) goto L_09150C;
    R1 = 0x7FFF;
    goto L_091510;
L_09150C:
    R1 = 0x8000;
    goto L_091510;
L_09150F:
    R1 = 0;
L_091510:
    return R1;
}
