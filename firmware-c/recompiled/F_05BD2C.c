// F_05BD2C recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05BD2C(u16 arg_0)
{
    u16 R1, R2;
    R1 = arg_0;
    R2 = (u16)(io_7B8D & 0xFF3F);
    if (arg_0 == 0) goto L_05BD3D;
    if (R1 == 1) goto L_05BD3F;
    if (R1 == 2) goto L_05BD42;
    R2 = (u16)(R2 | 0xC0);
    goto L_05BD44;
L_05BD3D:
    goto L_05BD44;
L_05BD3F:
    R2 = (u16)(R2 | 0x40);
    goto L_05BD44;
L_05BD42:
    R2 = (u16)(R2 | 0x80);
L_05BD44:
    io_7B8D = R2;
    return;
}
