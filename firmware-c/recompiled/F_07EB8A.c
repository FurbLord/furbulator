// F_07EB8A recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07EB8A(u16 arg_0)
{
    u16 R1, R2;
    if ((s16)arg_0 <= (s16)0x4FFF) goto L_07EB96;
    R1 = 0x6770;
    R2 = 0x66;
    return ((u32)R2 << 16) | R1;
L_07EB96:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_07EB9F;
    R1 = 0xAB18;
    R2 = 0x6B;
    return ((u32)R2 << 16) | R1;
L_07EB9F:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_07EBA8;
    R1 = 0x3268;
    R2 = 0x76;
    return ((u32)R2 << 16) | R1;
L_07EBA8:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_07EBB1;
    R1 = 0xEEC0;
    R2 = 0x70;
    return ((u32)R2 << 16) | R1;
L_07EBB1:
    R1 = 0x7610;
    R2 = 0x7B;
    return ((u32)R2 << 16) | R1;
}
