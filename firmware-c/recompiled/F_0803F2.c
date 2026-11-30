// F_0803F2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_08013D();
u16 F_08017F();
void F_080187();
void F_0803F2(void)
{
    u16 R1, s_1;
    if (g_50E9 == 0) goto L_08040F;
    R1 = F_08017F();
    s_1 = R1;
    F_08013D(s_1);
    g_50E9 = 0;
    g_4FE4 = 0;
    goto L_080411;
L_08040F:
    F_080187();
L_080411:
    return;
}
