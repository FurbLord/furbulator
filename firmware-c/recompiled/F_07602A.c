// F_07602A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_07602A(u16 arg_0, u16 arg_1, u16 arg_2, u16 arg_3)
{
    u16 R1, R2, t10, t11, t13, t19, t2, t4, t5;
L_07602D:
    t2 = (u16)(arg_3 + (u16)((((s32)(arg_2) + (s32)(1)) >> 16) & 1));
    t4 = arg_2;
    t5 = arg_3;
    arg_2 = (u16)(arg_2 + 1);
    arg_3 = t2;
    R1 = arg_0;
    R2 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    if (far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) != far_read((((s32)((t5 & 0x3F)) << 16) + (s32)(t4)))) goto L_07604C;
    t10 = arg_0;
    t11 = arg_1;
    t13 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t13;
    R1 = t10;
    R2 = t11;
    if (far_read((((s32)((t11 & 0x3F)) << 16) + (s32)(t10))) != 0) goto L_07604B;
    R1 = 0;
    return;
L_07604B:
    goto L_07602D;
L_07604C:
    t19 = (u16)((u16)(arg_3 + 0xFFFF) + (u16)((((s32)(arg_2) + (s32)(0xFFFF)) >> 16) & 1));
    arg_2 = (u16)(arg_2 + 0xFFFF);
    arg_3 = t19;
    R1 = (u16)(far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) - far_read((((s32)((arg_3 & 0x3F)) << 16) + (s32)(arg_2))));
    return;
}
