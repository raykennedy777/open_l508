.syntax unified
.thumb
.section .text.rst,"ax",%progbits
.global reset_hook
.thumb_func
reset_hook:
    push {lr}
    bl invalidate
    pop {pc}
