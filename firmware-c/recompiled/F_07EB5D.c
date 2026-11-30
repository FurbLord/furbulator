// F_07EB5D recompiled to C by tools/unsp_recompile.py (from the exact decompiled IR).
u32 F_07EB5D(u16 arg_0)
{
    u16 R1, R2;
    if ((s16)arg_0 <= (s16)0x4FFF) goto L_07EB69;
    R1 = 0x7AF0;
    R2 = 0x82;
    return ((u32)R2 << 16) | R1;
L_07EB69:
    if ((s16)arg_0 <= (s16)0x3FFF) goto L_07EB72;
    R1 = 0x93F0;
    R2 = 0x82;
    return ((u32)R2 << 16) | R1;
L_07EB72:
    if ((s16)arg_0 <= (s16)0x2FFF) goto L_07EB7B;
    R1 = 0xC5F0;
    R2 = 0x82;
    return ((u32)R2 << 16) | R1;
L_07EB7B:
    if ((s16)arg_0 <= (s16)0x1FFF) goto L_07EB84;
    R1 = 0xACF0;
    R2 = 0x82;
    return ((u32)R2 << 16) | R1;
L_07EB84:
    R1 = 0xDEF0;
    R2 = 0x82;
    return ((u32)R2 << 16) | R1;
}
