#ifndef HOLMES_H_
#define HOLMES_H_

#include <stdint.h>

#define HOLMES_PRELUDE                                                                                           \
        holmes_top_deferer++;                                                                                    \
        holmes_return_adresses[holmes_top_deferer] = __builtin_extract_return_addr(__builtin_return_address(0)); \
        void *holmes_return_adress_adress = (void *)(((uintptr_t)__builtin_frame_address(0)) + 8);               \
        asm goto ("leaq %l[holmes_after_wrapped](%%rip), %%rax\n\t"                                              \
                  "movq %%rax, (%[return_adress_adress])"                                                        \
                  :                                                                                              \
                  : [return_adress_adress] "r" (holmes_return_adress_adress)                                     \
                  : "rax"                                                                                        \
                  : holmes_after_wrapped);                                                                       \
        goto holmes_body;                                                                                        \
    holmes_after_wrapped:                                                                                        \
        asm volatile ("movq %%rax, -16(%%rsp)\n\t"                                                               \
                      "movups %%xmm0, -32(%%rsp)\n\t"                                                            \
                      "movq %[top_deferer], %%rax\n\t"                                                           \
                      "shlq $3, %%rax\n\t"                                                                       \
                      "leaq %[return_adresses], %%r11\n\t"                                                       \
                      "pushq (%%r11, %%rax)\n\t"                                                                 \
                      "subq $56, %%rsp\n\t"                                                                      \
                      "call holmes_defer_ender\n\t"                                                              \
                      "addq $56, %%rsp\n\t"                                                                      \
                      "movq -8(%%rsp), %%rax\n\t"                                                                \
                      "movups -24(%%rsp), %%xmm0\n\t"                                                            \
                      "ret"                                                                                      \
                      : [top_deferer] "+m" (holmes_top_deferer), "=m" (*holmes_return_adresses)                  \
                      : [return_adresses] "m" (holmes_return_adresses)                                           \
                      : "rax", "xmm0", "r11");                                                                   \
    holmes_body:                                                                                                 \
        do {} while (0)

#define HOLMES_DEFER(function_ptr, arg)                                                                        \
    do {                                                                                                       \
        holmes_defered_functions[holmes_top_deferer][holmes_defer_count[holmes_top_deferer]] = (function_ptr); \
        holmes_arguments[holmes_top_deferer][holmes_defer_count[holmes_top_deferer]] = (arg);                  \
        holmes_defer_count[holmes_top_deferer]++;                                                              \
    } while (0)

static int32_t holmes_top_deferer = -1;
static void *holmes_return_adresses[1024] = { 0 };
static size_t holmes_defer_count[1024] = { 0 }; 
static void (*(holmes_defered_functions[1024][16]))(void *) = { 0 };
static void *(holmes_arguments[1024][16]) = { 0 };

static void holmes_defer_ender(void) {
    for (int64_t i = holmes_defer_count[holmes_top_deferer] - 1; i >= 0; i--) {
        holmes_defered_functions[holmes_top_deferer][i](holmes_arguments[holmes_top_deferer][i]);
    }

    holmes_defer_count[holmes_top_deferer] = 0;
    holmes_top_deferer--;
}


#endif /* HOLMES_H_ */
