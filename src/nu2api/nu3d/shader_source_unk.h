// The text that every material's shader is built from: HLSL with the shader
// builder's own #pragma nu2_... It is one text; the parts are only here because
// the compiler takes no string over 64 KB. It ends without a 0.
#ifndef SHADER_SOURCE_UNK_H
#define SHADER_SOURCE_UNK_H

struct shadersource_s {
    char part1[42398];
    char part2[56656];
    char part3[47896];
    char part4[48502];
};

#ifdef __cplusplus
extern "C"
#else
extern
#endif
    struct shadersource_s g_unk0093c2a0;

#endif
