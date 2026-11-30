// F_073455 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_073455(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2;
    io_7A3D = 0xC;
    io_7A50 = 0x100;
    io_7A51 = 0;
    R1 = arg_2;
    R2 = 0xFFFF;
    if (arg_2 == 0) goto L_073471;
    if (R1 == 1) goto L_073473;
    if (R1 == 2) goto L_073475;
    if (R1 == 3) goto L_073477;
    R1 = 0xFFFF;
    return;
L_073471:
    goto L_073479;
L_073473:
    goto L_0734A0;
L_073475:
    goto L_0734CF;
L_073477:
    goto L_0734FE;
L_073479:
    io_7A80 = 0x200;
    io_7A59 = 1;
    io_7ABE = (u16)(io_7ABE & 0xFFF0);
    io_7A81 = 0x7A35;
    io_7A82 = arg_0;
    io_7A83 = 0x100;
    io_7A84 = 0;
    io_7A85 = arg_1;
    io_7A86 = 0;
    io_7A37 = 0x800;
    R1 = 0x800;
    goto L_07352B;
L_0734A0:
    io_7A88 = 0x200;
    io_7A59 = 1;
    io_7ABE = (u16)(io_7ABE & 0xFF0F);
    io_7A89 = 0x7A35;
    io_7A8A = arg_0;
    io_7A8B = 0x100;
    io_7A8C = 0;
    io_7A8D = arg_1;
    io_7A8E = 0;
    io_7A31 = 0x400;
    io_7A88 = 0x4085;
    io_7A37 = 0x800;
    R1 = 0x800;
    goto L_07352B;
L_0734CF:
    io_7A90 = 0x200;
    io_7A59 = 1;
    io_7ABE = (u16)(io_7ABE & 0xF0FF);
    io_7A91 = 0x7A35;
    io_7A92 = arg_0;
    io_7A93 = 0x100;
    io_7A94 = 0;
    io_7A95 = arg_1;
    io_7A96 = 0;
    io_7A31 = 0x400;
    io_7A90 = 0x4085;
    io_7A37 = 0x800;
    R1 = 0x800;
    goto L_07352B;
L_0734FE:
    io_7A98 = 0x200;
    io_7A59 = 1;
    io_7ABE = (u16)(io_7ABE & 0xFFF);
    io_7A99 = 0x7A35;
    io_7A9A = arg_0;
    io_7A9B = 0x100;
    io_7A9C = 0;
    io_7A9D = arg_1;
    io_7A9E = 0;
    io_7A31 = 0x400;
    io_7A98 = 0x4085;
    io_7A37 = 0x800;
    R1 = 0x800;
L_07352B:
    R1 = 0;
    return;
}
