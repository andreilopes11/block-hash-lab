    .text

#ifdef _WIN64
#define STATE_REG %rcx
#define BLOCK_REG %rdx
#else
#define STATE_REG %rdi
#define BLOCK_REG %rsi
#endif

    .globl asm_mix_block
#ifndef _WIN64
    .type asm_mix_block, @function
#endif

asm_mix_block:
    movq 0(STATE_REG), %rax
    movq 8(STATE_REG), %r10

    movq 0(BLOCK_REG), %r8
    movq 8(BLOCK_REG), %r9

    xorq %r8, %rax
    xorq %r9, %r10

    rolq $13, %rax
    rorq $7, %r10

    addq %r10, %rax
    xorq %rax, %r10

    movabsq $0x9e3779b97f4a7c15, %r11
    imulq %r11, %rax

    movabsq $0xbf58476d1ce4e5b9, %r11
    addq %r11, %r10

    xorq %r10, %rax
    rolq $17, %rax

    movabsq $0x94d049bb133111eb, %r11
    imulq %r11, %r10

    addq %rax, %r10
    rorq $11, %r10

    movq %rax, 0(STATE_REG)
    movq %r10, 8(STATE_REG)

    ret

#ifndef _WIN64
    .size asm_mix_block, .-asm_mix_block
    .section .note.GNU-stack,"",@progbits
#endif