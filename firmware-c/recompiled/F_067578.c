// F_067578 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_05D2E5();
void F_05D9D0();
u32 F_067BAE();
u32 F_068190();
void F_07B907();
u16 F_084859();
u16 F_08D0BC();
u32 F_08FC17();
void F_067578(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, t10, t12, t20, t22, t4, t6, t8;
    s32 _rv;
    s_3 = arg_0;
    if (arg_1 != 0) goto L_067586;
    if (s_3 != 0) goto L_067586;
    goto L_067650;
L_067586:
    t4 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1));
    s_5 = (u16)(arg_0 + 2);
    s_4 = t4;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((u16)(R1 & 0x7FFF) == 6) goto L_0675D2;
    if (g_53FC == 8) goto L_0675D2;
    if (g_4FE7 == 0xFF) goto L_0675D2;
    if (g_4370 == 7) goto L_0675D2;
    s_4 = 0x64;
    R1 = F_084859(s_4);
    if (R1 > 0x18) goto L_0675D2;
    t6 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(2)) >> 16) & 1));
    s_5 = (u16)(arg_0 + 2);
    s_4 = t6;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = 0x20;
    s_5 = 0;
    s_4 = (u16)(R1 & 0x7FFF);
    _rv = F_067BAE(s_6, s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    arg_0 = R1;
    arg_1 = R2;
L_0675D2:
    t8 = arg_1;
    s_5 = arg_0;
    s_4 = t8;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if (R1 == 0xFFFF) goto L_06760A;
    t10 = arg_1;
    s_5 = arg_0;
    s_4 = t10;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    _rv = F_068190(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    t12 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    s_5 = (u16)(arg_0 + 1);
    s_4 = t12;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = s_2;
    s_5 = s_1;
    s_4 = ((R1 >> 4) >> 4);
    F_07B907(s_6, s_5, s_4);
L_06760A:
    s_4 = 8;
    R1 = F_08D0BC(s_4);
    if (R1 != 0) goto L_06761E;
    s_4 = 9;
    R1 = F_08D0BC(s_4);
    if (R1 == 0) goto L_067650;
L_06761E:
    s_4 = 0xC;
    _rv = F_05D2E5(s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    t20 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    s_5 = (u16)(arg_0 + 1);
    s_4 = t20;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    if ((u16)(R1 & 0xFF) == 0xFF) goto L_067650;
    if (g_54CC == 0) goto L_067650;
    t22 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    s_5 = (u16)(arg_0 + 1);
    s_4 = t22;
    _rv = F_08FC17(s_5, s_4); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = (u16)(R1 & 0xFF);
    F_05D9D0(s_4);
L_067650:
    return;
}
