// F_062C25 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_0629B7();
void F_0629BF();
void F_0629E4();
u32 F_07976E();
u32 F_062C25(void)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t11, t12, t16, t17, t2, t3, t7, t8;
    s32 _rv;
    _rv = F_07976E(); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_6 = R1;
    s_5 = R2;
    t2 = (u16)(s_6 - g_50BB);
    t3 = (u16)((u16)(s_5 + (u16)~g_50BC) + (u16)(((((s32)(s_6) + (s32)((u16)~(u16)(g_50BB))) + (s32)(1)) >> 16) & 1));
    s_3 = (u16)((u16)(s_5 + (u16)~g_50BC) + (u16)(((((s32)(s_6) + (s32)((u16)~(u16)(g_50BB))) + (s32)(1)) >> 16) & 1));
    s_4 = t2;
    R2 = 0x50BB;
    if (t3 < 0) goto L_062C4D;
    if (s_3 != 0) goto L_062C3E;
    if (s_4 <= 0x28) goto L_062C4D;
L_062C3E:
    t7 = s_6;
    t8 = s_5;
    g_50BB = s_6;
    g_50BC = t8;
    s_7 = 0xFFFF;
    F_0629E4(s_7);
    R2 = t7;
L_062C4D:
    R1 = F_0629B7();
    if ((s16)R1 > (s16)9) goto L_062C77;
    t11 = (u16)(s_6 - g_50BD);
    t12 = (u16)((u16)(s_5 + (u16)~g_50BE) + (u16)(((((s32)(s_6) + (s32)((u16)~(u16)(g_50BD))) + (s32)(1)) >> 16) & 1));
    s_1 = (u16)((u16)(s_5 + (u16)~g_50BE) + (u16)(((((s32)(s_6) + (s32)((u16)~(u16)(g_50BD))) + (s32)(1)) >> 16) & 1));
    s_2 = t11;
    R2 = 0x50BD;
    if (t12 < 0) goto L_062C77;
    if (s_1 != 0) goto L_062C62;
    if (s_2 <= 0x28) goto L_062C77;
L_062C62:
    t16 = s_6;
    t17 = s_5;
    g_50BD = s_6;
    g_50BE = t17;
    R2 = t16;
    if (g_50ED != 0) goto L_062C77;
    s_7 = 0xFFF6;
    F_0629BF(s_7);
L_062C77:
    R1 = F_0629B7();
    if ((s16)R1 > (s16)0x32) goto L_062C85;
    g_4FE0 = (u16)(g_4FE0 | 1);
    goto L_062C8F;
L_062C85:
    g_4FE0 = (u16)(g_4FE0 & 0xFFFE);
L_062C8F:
    return ((u32)R2 << 16) | R1;
}
