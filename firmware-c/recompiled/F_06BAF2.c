// F_06BAF2 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_06B033();
void F_06B2B1();
void F_06B52F();
void F_06B808();
void F_06BAE8();
void F_06BAF2(u16 arg_0)
{
    u16 R2;
    F_06BAE8();
    if (arg_0 == 0) goto L_06BAFE;
    if (arg_0 == 1) goto L_06BB03;
    goto L_06BB08;
L_06BAFE:
    F_06B033();
    F_06B2B1();
    goto L_06BB09;
L_06BB03:
    F_06B52F();
    F_06B808();
    goto L_06BB09;
L_06BB08:
    return;
L_06BB09:
    io_7050 = 0x20C7;
    R2 = 0x20C7;
    return;
}
