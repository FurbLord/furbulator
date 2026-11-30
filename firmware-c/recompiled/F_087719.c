// F_087719 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_087709();
void F_087719(void)
{
    u16 s_1;
    F_087709();
    s_1 = 0;
L_087721:
    if ((s16)s_1 > (s16)0x1F) goto L_08772A;
    s_1 = (u16)(s_1 + 1);
    goto L_087721;
L_08772A:
    return;
}
