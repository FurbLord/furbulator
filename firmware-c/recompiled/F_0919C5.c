// F_0919C5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05D1D2();
void F_05DECB();
void F_05DEF5();
void F_06FD32();
void F_083D1A();
u16 F_083F03();
void F_08E687();
void F_091DD3();
void F_0919C5(u16 arg_0)
{
    u16 R1, s_1;
    F_083D1A();
    s_1 = 0;
    F_06FD32(s_1);
    s_1 = 1;
    F_06FD32(s_1);
    F_08E687();
    F_091DD3();
    R1 = F_083F03();
    g_551B = R1;
    s_1 = g_551B;
    F_05DEF5(s_1);
    if (arg_0 == 0) goto L_0919F3;
    F_05D1D2();
    goto L_0919F5;
L_0919F3:
    F_05DECB();
L_0919F5:
    return;
}
