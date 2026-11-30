// F_0672C5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0629BF();
void F_0629E4();
void F_08003F();
void F_080064();
void F_080089();
u32 F_08FC17();
void F_0672C5(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, t1, t3, t5, t7, t9;
    s32 _rv;
    if (g_53FC != 8) goto L_0672D0;
    goto L_06733B;
L_0672D0:
    if (g_54CD == 0) goto L_0672D8;
    goto L_06733B;
L_0672D8:
    if (g_50ED != 0) goto L_0672F6;
    if (g_50EC != 0) goto L_0672F6;
    t1 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(8)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 8);
    s_1 = t1;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_0629BF(s_1);
L_0672F6:
    t3 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(9)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 9);
    s_1 = t3;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_0629E4(s_1);
    t5 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(6)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 6);
    s_1 = t5;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_08003F(s_1);
    t7 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(7)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 7);
    s_1 = t7;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_080064(s_1);
    t9 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(5)) >> 16) & 1));
    s_2 = (u16)(arg_0 + 5);
    s_1 = t9;
    _rv = F_08FC17(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = R1;
    F_080089(s_1);
L_06733B:
    return;
}
