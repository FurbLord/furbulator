// F_0574B0 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0574B0(u16 arg_0)
{
    u16 R2, t0, t2, t4, t6;
    if (arg_0 == 0) goto L_0574C0;
    if (arg_0 == 1) goto L_0574CD;
    if (arg_0 == 2) goto L_0574DA;
    if (arg_0 == 3) goto L_0574E7;
    goto L_0574F4;
L_0574C0:
    t0 = (u16)(io_7013 & 0xFFF7);
    io_7013 = (u16)(io_7013 & 0xFFF7);
    R2 = t0;
    goto L_0574F4;
L_0574CD:
    t2 = (u16)(io_7019 & 0xFFF7);
    io_7019 = (u16)(io_7019 & 0xFFF7);
    R2 = t2;
    goto L_0574F4;
L_0574DA:
    t4 = (u16)(io_7005 & 0xFFF7);
    io_7005 = (u16)(io_7005 & 0xFFF7);
    R2 = t4;
    goto L_0574F4;
L_0574E7:
    t6 = (u16)(io_700D & 0xFFF7);
    io_700D = (u16)(io_700D & 0xFFF7);
    R2 = t6;
    goto L_0574F4;
L_0574F4:
    return;
}
