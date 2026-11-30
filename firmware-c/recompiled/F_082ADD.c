// F_082ADD recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
void F_082BA0();
void F_082BBE();
void F_082ADD(u16 arg_0, u16 arg_1, u16 arg_2)
{
    u16 R1, R2, t18, t31, t44, t57, t70;
    F_082BA0();
    io_7942 = (u16)(arg_0 | 0x80);
    io_7942 = 0;
    io_7942 = 0;
    io_7942 = 0;
    io_7942 = 0;
    io_7942 = 0;
    io_7942 = 0;
    R2 = 0;
L_082B0E:
    if ((u16)(io_7945 & 0x10) == 0) goto L_082B17;
    goto L_082B0E;
L_082B17:
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    t18 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(1)) >> 16) & 1));
    arg_1 = (u16)(arg_1 + 1);
    arg_2 = t18;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    t31 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(1)) >> 16) & 1));
    arg_1 = (u16)(arg_1 + 1);
    arg_2 = t31;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    t44 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(1)) >> 16) & 1));
    arg_1 = (u16)(arg_1 + 1);
    arg_2 = t44;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    t57 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(1)) >> 16) & 1));
    arg_1 = (u16)(arg_1 + 1);
    arg_2 = t57;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    t70 = (u16)(arg_2 + (u16)((((s32)(arg_1) + (s32)(1)) >> 16) & 1));
    arg_1 = (u16)(arg_1 + 1);
    arg_2 = t70;
    far_write((((s32)((arg_2 & 0x3F)) << 16) + (s32)(arg_1)), io_7944);
    F_082BBE();
    R1 = 0;
    return;
}
