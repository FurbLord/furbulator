// F_07CE08 recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07CE08(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, s_1, s_2, s_3, t16, t17, t27, t28, t3, t44, t45, t8;
    s32 t32;
    t3 = (u16)((u16)((u16)(((s32)(s16)(arg_2) >> 15)) + arg_1) + (u16)((((s32)((u16)(((s32)(s16)(arg_2) >> 1))) + (s32)(arg_0)) >> 16) & 1));
    arg_0 = (u16)((u16)(((s32)(s16)(arg_2) >> 1)) + arg_0);
    arg_1 = t3;
    if ((u16)(arg_2 & 1) == 0) goto L_07CE3E;
    t8 = ((far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) >> 4) >> 4);
    s_3 = ((far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0))) >> 4) >> 4);
    t16 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    t17 = (u16)(arg_0 + 1);
    s_1 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = t17;
    arg_1 = t16;
    s_3 = (u16)(t8 | (u16)((u16)(far_read((((s32)((t16 & 0x3F)) << 16) + (s32)(t17))) << 4) << 4));
    t27 = (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(t17))) & 0xFF);
    t28 = s_1;
    s_2 = (u16)(far_read((((s32)((s_1 & 0x3F)) << 16) + (s32)(t17))) & 0xFF);
    t32 = ((s32)(t27) | (s32)((far_read((((s32)((t28 & 0x3F)) << 16) + (s32)(t17))) & 0xFF00)));
    s_2 = (u16)(t27 | (u16)(far_read((((s32)((t28 & 0x3F)) << 16) + (s32)(t17))) & 0xFF00));
    R1 = t17;
    R2 = (u16)(t32);
    goto L_07CE4C;
L_07CE3E:
    s_3 = far_read((((s32)((arg_1 & 0x3F)) << 16) + (s32)(arg_0)));
    t44 = (u16)(arg_0 + 1);
    t45 = (u16)(arg_1 + (u16)((((s32)(arg_0) + (s32)(1)) >> 16) & 1));
    arg_0 = (u16)(arg_0 + 1);
    arg_1 = t45;
    s_2 = far_read((((s32)((t45 & 0x3F)) << 16) + (s32)(t44)));
L_07CE4C:
    R1 = s_3;
    R2 = s_2;
    return ((u32)R2 << 16) | R1;
}
