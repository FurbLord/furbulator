// F_085BA5 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_085BA5(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, R3, R4, s_1, t1, t4, t7;
    R1 = arg_1;
    R2 = arg_3;
    if (arg_4 == 0) goto L_085BE4;
    R3 = (u16)(arg_0 + 1);
    R4 = far_read((((s32)((R1 & 0x3F)) << 16) + (s32)(arg_0)));
    if (arg_0 < 0xFFFF) goto L_085BB2;
    R1 = (u16)(R1 + 1);
L_085BB2:
    arg_0 = R3;
    t1 = arg_2;
    far_write((((s32)((R2 & 0x3F)) << 16) + (s32)(arg_2)), ((R4 >> 4) >> 4));
    R3 = (u16)(t1 + 1);
    if (t1 < 0xFFFF) goto L_085BBB;
    R2 = (u16)(R2 + 1);
L_085BBB:
    arg_2 = R3;
    R3 = (u16)(arg_4 + 0xFFFF);
    if (arg_4 == 1) goto L_085BE4;
    arg_4 = R3;
L_085BC0:
    R3 = (u16)(arg_0 + 1);
    R4 = far_read((((s32)((R1 & 0x3F)) << 16) + (s32)(arg_0)));
    if (arg_0 < 0xFFFF) goto L_085BC6;
    R1 = (u16)(R1 + 1);
L_085BC6:
    arg_0 = R3;
    s_1 = R2;
    t4 = arg_2;
    far_write((((s32)((R2 & 0x3F)) << 16) + (s32)(arg_2)), (u16)(R4 & 0xFF));
    R2 = s_1;
    R3 = (u16)(t4 + 1);
    if (t4 < 0xFFFF) goto L_085BD1;
    R2 = (u16)(R2 + 1);
L_085BD1:
    arg_2 = R3;
    R3 = (u16)(arg_4 + 0xFFFF);
    if (arg_4 == 1) goto L_085BE4;
    arg_4 = R3;
    t7 = arg_2;
    far_write((((s32)((R2 & 0x3F)) << 16) + (s32)(arg_2)), ((R4 >> 4) >> 4));
    R3 = (u16)(t7 + 1);
    if (t7 < 0xFFFF) goto L_085BDE;
    R2 = (u16)(R2 + 1);
L_085BDE:
    arg_2 = R3;
    R3 = (u16)(arg_4 + 0xFFFF);
    if (arg_4 == 1) goto L_085BE4;
    arg_4 = R3;
    goto L_085BC0;
L_085BE4:
    return;
}
