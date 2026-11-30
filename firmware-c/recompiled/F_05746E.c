// F_05746E recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05746E(u16 arg_0)
{
    u16 R2;
    if (arg_0 == 0) goto L_05747E;
    if (arg_0 == 1) goto L_05748A;
    if (arg_0 == 2) goto L_057496;
    if (arg_0 == 3) goto L_0574A2;
    goto L_0574AE;
L_05747E:
    io_7013 = (u16)(io_7013 | 8);
    R2 = 0x7013;
    goto L_0574AE;
L_05748A:
    io_7019 = (u16)(io_7019 | 8);
    R2 = 0x7019;
    goto L_0574AE;
L_057496:
    io_7005 = (u16)(io_7005 | 8);
    R2 = 0x7005;
    goto L_0574AE;
L_0574A2:
    io_700D = (u16)(io_700D | 8);
    R2 = 0x700D;
    goto L_0574AE;
L_0574AE:
    return;
}
