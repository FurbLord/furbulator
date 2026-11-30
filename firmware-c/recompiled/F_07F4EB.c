// F_07F4EB recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07F3FD();
u16 F_07F510();
void F_07F556();
u16 F_07F604();
u16 F_07F4EB(void)
{
    u16 R1, s_1;
    F_07F556();
    if (g_552A == g_552B) goto L_07F50E;
L_07F4FA:
    R1 = F_07F604();
    if (R1 != 0) goto L_07F50C;
    s_1 = 0;
    R1 = F_07F510(s_1);
    s_1 = R1;
    F_07F3FD(s_1);
    goto L_07F4FA;
L_07F50C:
    R1 = 1;
    return R1;
L_07F50E:
    R1 = 0;
    return R1;
}
