// F_05751C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05751C(u16 arg_0, u16 arg_1, u16 arg_2)
{
    if (arg_0 != 0) goto L_057535;
    g_5A0C = (u16)(arg_1 + g_5A0C);
    g_5A0D = (u16)(arg_2 + g_5A0D);
    goto L_057573;
L_057535:
    if (arg_0 != 1) goto L_05754B;
    g_5A0E = (u16)(arg_1 + g_5A0E);
    g_5A0F = (u16)(arg_2 + g_5A0F);
    goto L_057573;
L_05754B:
    if (arg_0 != 2) goto L_057561;
    g_5A10 = (u16)(arg_1 + g_5A10);
    g_5A11 = (u16)(arg_2 + g_5A11);
    goto L_057573;
L_057561:
    g_5A12 = (u16)(arg_1 + g_5A12);
    g_5A13 = (u16)(arg_2 + g_5A13);
L_057573:
    g_5A0B = 1;
    return;
}
