// F_071C4D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u16 F_071BCF();
u16 F_071BE9();
u16 F_071C03();
u16 F_071C4D(void)
{
    u16 R1, s_1, s_2, s_3, s_4;
    s_4 = 0;
    R1 = F_071BCF();
    s_3 = R1;
    R1 = F_071BE9();
    s_2 = R1;
    R1 = F_071C03();
    s_1 = R1;
    if ((s16)s_3 <= (s16)0x40) goto L_071C62;
    goto L_071D17;
L_071C62:
    if ((s_3 != 0xFFBF) && ((s16)s_3 >= (s16)0xFFBF)) goto L_071C68;
    goto L_071D17;
L_071C68:
    if ((s16)s_2 <= (s16)0x40) goto L_071C6E;
L_071C6C:
    goto L_071D17;
L_071C6E:
    if ((s_2 == 0xFFBF) || ((s16)s_2 < (s16)0xFFBF)) goto L_071C6C;
    if ((s16)s_1 <= (s16)0x40) goto L_071C78;
L_071C76:
    goto L_071D17;
L_071C78:
    if ((s_1 == 0xFFBF) || ((s16)s_1 < (s16)0xFFBF)) goto L_071C76;
    if ((s16)g_5A53 <= (s16)0x30) goto L_071C8E;
    if ((s16)g_5A53 > (s16)0x7E) goto L_071C8E;
    s_4 = (u16)(s_4 | 0x20);
    goto L_071D17;
L_071C8E:
    if ((s16)g_5A51 <= (s16)0x37) goto L_071CA0;
    if ((s16)g_5A51 > (s16)0x7E) goto L_071CA0;
    s_4 = (u16)(s_4 | 1);
    goto L_071D17;
L_071CA0:
    if ((s16)g_5A4F <= (s16)0x80) goto L_071CB3;
    if ((s16)g_5A4F > (s16)0xCE) goto L_071CB3;
    s_4 = (u16)(s_4 | 4);
    goto L_071D17;
L_071CB3:
    if ((s16)g_5A4F <= (s16)0x80) goto L_071CCC;
    if ((s16)g_5A4F > (s16)0xEC) goto L_071CCC;
    if ((s16)g_5A53 > (s16)0x2F) goto L_071CCC;
    s_4 = (u16)(s_4 | 0x80);
    goto L_071D17;
L_071CCC:
    if ((s16)g_5A53 <= (s16)0x80) goto L_071CDE;
    if ((s16)g_5A53 > (s16)0xCE) goto L_071CDE;
    s_4 = (u16)(s_4 | 0x10);
    goto L_071D17;
L_071CDE:
    if ((s16)g_5A51 <= (s16)0x80) goto L_071CF0;
    if ((s16)g_5A51 > (s16)0xC7) goto L_071CF0;
    s_4 = (u16)(s_4 | 2);
    goto L_071D17;
L_071CF0:
    if ((s16)g_5A4F <= (s16)0x30) goto L_071D01;
    if ((s16)g_5A4F > (s16)0x7E) goto L_071D01;
    s_4 = (u16)(s_4 | 8);
    goto L_071D17;
L_071D01:
    if ((s16)g_5A4F <= (s16)0x12) goto L_071D17;
    if ((s16)g_5A4F > (s16)0x7E) goto L_071D17;
    if ((s16)g_5A53 > (s16)0x2F) goto L_071D17;
    s_4 = (u16)(s_4 | 0x40);
L_071D17:
    if (s_4 != 0) goto L_071D20;
    s_4 = g_54A1;
    goto L_071D25;
L_071D20:
    g_54A1 = s_4;
L_071D25:
    R1 = s_4;
    return R1;
}
