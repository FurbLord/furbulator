// F_084558 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_0842BD();
void F_084308();
u32 F_091644();
void F_084558(u16 arg_0, u16 arg_1)
{
    u16 R1, R2, s_1, s_2, s_3, s_4, s_5, s_6, s_7, t1, t13, t15, t3, t5;
    s32 _rv;
    t1 = arg_1;
    s_6 = arg_0;
    s_5 = t1;
    F_0842BD(s_6, s_5);
    t3 = arg_1;
    s_7 = arg_0;
    s_6 = t3;
    s_5 = 0x5C;
    _rv = F_091644(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    s_1 = R1;
    if (R2 != 0) goto L_084587;
    if (s_1 != 0) goto L_084587;
    t5 = arg_1;
    s_6 = arg_0;
    s_5 = t5;
    F_084308(s_6, s_5);
    return;
L_084587:
    if (far_read((((((s32)(s_3) + (s32)((u16)((((s32)(s_4) + (s32)(1)) >> 16) & 1))) & (s32)(0x3F)) << 16) + (s32)((u16)(s_4 + 1)))) != 0) goto L_0845AB;
    far_write((((s32)((s_3 & 0x3F)) << 16) + (s32)(s_4)), 0);
    t13 = arg_1;
    s_7 = arg_0;
    s_6 = t13;
    s_5 = 0x5C;
    _rv = F_091644(s_7, s_6, s_5); R1 = (u16)_rv; R2 = (u16)(_rv >> 16);
    s_4 = R1;
    s_3 = R2;
    s_2 = R1;
    if (R2 != 0) goto L_084587;
    if (s_2 != 0) goto L_084587;
L_0845AB:
    t15 = arg_1;
    s_6 = arg_0;
    s_5 = t15;
    F_084308(s_6, s_5);
    return;
}
