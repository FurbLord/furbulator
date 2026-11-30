// F_085B78 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_085B78(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3, u16 arg_4)
{
    u16 R1, R2, R3, R4, s_1, t1, t4;
    R1 = arg_1;
    R2 = arg_3;
    if (arg_4 == 0) goto L_085BA3;
L_085B7F:
    R3 = (u16)(arg_0 + 1);
    R4 = far_read((((s32)((R1 & 0x3F)) << 16) + (s32)(arg_0)));
    if (arg_0 < 0xFFFF) goto L_085B85;
    R1 = (u16)(R1 + 1);
L_085B85:
    arg_0 = R3;
    s_1 = R2;
    t1 = arg_2;
    far_write((((s32)((R2 & 0x3F)) << 16) + (s32)(arg_2)), (u16)(R4 & 0xFF));
    R2 = s_1;
    R3 = (u16)(t1 + 1);
    if (t1 < 0xFFFF) goto L_085B90;
    R2 = (u16)(R2 + 1);
L_085B90:
    arg_2 = R3;
    R3 = (u16)(arg_4 + 0xFFFF);
    if (arg_4 == 1) goto L_085BA3;
    arg_4 = R3;
    t4 = arg_2;
    far_write((((s32)((R2 & 0x3F)) << 16) + (s32)(arg_2)), ((R4 >> 4) >> 4));
    R3 = (u16)(t4 + 1);
    if (t4 < 0xFFFF) goto L_085B9D;
    R2 = (u16)(R2 + 1);
L_085B9D:
    arg_2 = R3;
    R3 = (u16)(arg_4 + 0xFFFF);
    if (arg_4 == 1) goto L_085BA3;
    arg_4 = R3;
    goto L_085B7F;
L_085BA3:
    return;
}
