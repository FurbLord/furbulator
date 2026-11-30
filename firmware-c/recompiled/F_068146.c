// F_068146 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06225C();
u16 F_066134();
void F_06805B();
u32 F_06F99C();
u32 F_06FD70();
u32 F_08659E();
void F_068146(u16 arg_0)
{
    u16 R1, R2, s_1, s_2;
    s32 _rv;
    s_1 = arg_0;
    F_06805B(s_1);
    s_1 = arg_0;
    R1 = F_066134(s_1);
    g_54D6 = R1;
    F_06225C();
    g_4F7B = 0;
    s_1 = 0;
    _rv = F_06FD70(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_1 = arg_0;
    _rv = F_08659E(s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_2 = R1;
    s_1 = R2;
    _rv = F_06F99C(s_2, s_1); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    return;
}
