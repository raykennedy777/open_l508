.syntax unified
.thumb
.section .text.inv,"ax",%progbits
.global invalidate
.thumb_func
invalidate:
    movw r1, #0x9700
    movt r1, #0x2000
    movs r2, #0
    str r2, [r1]
    strb r2, [r1, #19]
    bx lr
