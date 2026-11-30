// F_05757D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_05757D(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R2;
    if (arg_0 == 0) goto L_057585;
    goto L_0575D8;
L_057585:
    if (arg_1 == 0) goto L_057593;
    if (arg_1 == 1) goto L_0575A4;
    if (arg_1 == 2) goto L_0575B5;
    if (arg_1 == 3) goto L_0575C7;
    goto L_0575D8;
L_057593:
    io_7013 = (u16)((u16)(io_7013 & 0xFFFB) | (u16)((u16)(arg_2 & 1) << 2));
    R2 = 0x7013;
    goto L_0575D8;
L_0575A4:
    io_7013 = (u16)((u16)(io_7013 & 0xFFEF) | (u16)((u16)(arg_2 & 1) << 4));
    R2 = 0x7013;
    goto L_0575D8;
L_0575B5:
    io_7013 = (u16)((u16)(io_7013 & 0xFEFF) | (u16)((u16)((u16)(arg_2 & 1) << 4) << 4));
    R2 = 0x7013;
    goto L_0575D8;
L_0575C7:
    io_7012 = (u16)((u16)(io_7012 & 0xFFF3) | (u16)((u16)(arg_2 & 3) << 2));
    R2 = 0x7012;
    goto L_0575D8;
L_0575D8:
    if (arg_0 == 1) goto L_0575DD;
    goto L_057630;
L_0575DD:
    if (arg_1 == 0) goto L_0575EB;
    if (arg_1 == 1) goto L_0575FC;
    if (arg_1 == 2) goto L_05760D;
    if (arg_1 == 3) goto L_05761F;
    goto L_057630;
L_0575EB:
    io_7019 = (u16)((u16)(io_7019 & 0xFFFB) | (u16)((u16)(arg_2 & 1) << 2));
    R2 = 0x7019;
    goto L_057630;
L_0575FC:
    io_7019 = (u16)((u16)(io_7019 & 0xFFEF) | (u16)((u16)(arg_2 & 1) << 4));
    R2 = 0x7019;
    goto L_057630;
L_05760D:
    io_7019 = (u16)((u16)(io_7019 & 0xFEFF) | (u16)((u16)((u16)(arg_2 & 1) << 4) << 4));
    R2 = 0x7019;
    goto L_057630;
L_05761F:
    io_7018 = (u16)((u16)(io_7018 & 0xFFF3) | (u16)((u16)(arg_2 & 3) << 2));
    R2 = 0x7018;
    goto L_057630;
L_057630:
    if (arg_0 == 2) goto L_057635;
    goto L_057688;
L_057635:
    if (arg_1 == 0) goto L_057643;
    if (arg_1 == 1) goto L_057654;
    if (arg_1 == 2) goto L_057665;
    if (arg_1 == 3) goto L_057677;
    goto L_057688;
L_057643:
    io_7005 = (u16)((u16)(io_7005 & 0xFFFB) | (u16)((u16)(arg_2 & 1) << 2));
    R2 = 0x7005;
    goto L_057688;
L_057654:
    io_7005 = (u16)((u16)(io_7005 & 0xFFEF) | (u16)((u16)(arg_2 & 1) << 4));
    R2 = 0x7005;
    goto L_057688;
L_057665:
    io_7005 = (u16)((u16)(io_7005 & 0xFEFF) | (u16)((u16)((u16)(arg_2 & 1) << 4) << 4));
    R2 = 0x7005;
    goto L_057688;
L_057677:
    io_7004 = (u16)((u16)(io_7004 & 0xFFF3) | (u16)((u16)(arg_2 & 3) << 2));
    R2 = 0x7004;
    goto L_057688;
L_057688:
    if (arg_0 == 3) goto L_05768D;
    goto L_0576E0;
L_05768D:
    if (arg_1 == 0) goto L_05769B;
    if (arg_1 == 1) goto L_0576AC;
    if (arg_1 == 2) goto L_0576BD;
    if (arg_1 == 3) goto L_0576CF;
    goto L_0576E0;
L_05769B:
    io_700D = (u16)((u16)(io_700D & 0xFFFB) | (u16)((u16)(arg_2 & 1) << 2));
    R2 = 0x700D;
    goto L_0576E0;
L_0576AC:
    io_700D = (u16)((u16)(io_700D & 0xFFEF) | (u16)((u16)(arg_2 & 1) << 4));
    R2 = 0x700D;
    goto L_0576E0;
L_0576BD:
    io_700D = (u16)((u16)(io_700D & 0xFEFF) | (u16)((u16)((u16)(arg_2 & 1) << 4) << 4));
    R2 = 0x700D;
    goto L_0576E0;
L_0576CF:
    io_700C = (u16)((u16)(io_700C & 0xFFF3) | (u16)((u16)(arg_2 & 3) << 2));
    R2 = 0x700C;
    goto L_0576E0;
L_0576E0:
    return;
}
