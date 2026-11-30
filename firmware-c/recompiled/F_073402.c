// F_073402 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_073402(u16 arg_0)
{
    u16 R1, R2, R3, R4, _c073409, _c07341C;
    R2 = 0xFFFF;
    R3 = 0xFF;
L_073409:
    _c073409 = R2 == 1;
    R2 = (u16)(R2 + 0xFFFF);
    if (_c073409) goto L_07341C;
    R1 = g_0C5B;
    if (g_0C5B != 0) goto L_07341E;
    R1 = io_7A59;
    if ((u16)(io_7A59 & 1) == 0) goto L_073409;
    R2 = 1;
    R4 = arg_0;
    if (arg_0 == 0) goto L_07341F;
    if (R4 == 1) goto L_073427;
    if (R4 == 2) goto L_07342F;
    if (R4 == 3) goto L_073437;
    return;
L_07341C:
    _c07341C = R3 != 1;
    R3 = (u16)(R3 + 0xFFFF);
    if (_c07341C) goto L_073409;
L_07341E:
    R2 = 0;
L_07341F:
    io_7ABF = 1;
    io_7A59 = 1;
    R1 = 1;
    goto L_07343F;
L_073427:
    io_7ABF = 2;
    io_7A59 = 1;
    R1 = 1;
    goto L_07343F;
L_07342F:
    io_7ABF = 4;
    io_7A59 = 1;
    R1 = 1;
    goto L_07343F;
L_073437:
    io_7ABF = 8;
    io_7A59 = 1;
    R1 = 1;
    goto L_07343F;
L_07343F:
    io_7A3D = 0;
    io_7A31 = 0;
    io_7A40 = 0x10;
    io_7A37 = 0x2000;
    R1 = R2;
    if (R2 == 0) goto L_073451;
    R1 = 0;
    return;
L_073451:
    R1 = 0xFFFE;
    return;
}
