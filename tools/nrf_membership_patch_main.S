.syntax unified
.thumb
.section .text.main,"ax",%progbits

.equ LIGHT, 0x200066C0
.equ REC,   0x20009700
.equ POWER, 0x2000767C
.equ MAGIC, 0x3830354C
.equ HDR,   0x00211401

.global save_then_shutdown
.thumb_func
save_then_shutdown:
    push {r4, r5, lr}
    ldr r5, =REC
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
    ldr r4, =LIGHT
    ldrb r0, [r4, #0x0c]
    subs r1, r0, #1
    cmp r1, #4
    bhi .Lsave_done
    ldrb r1, [r4, #1]
    cmp r1, #4
    bhi .Lsave_done
    ldrb r1, [r4, #0x0f]
    ldr r0, =HDR
    str r0, [r5, #4]
    add.w r0, r4, #0x48
    add.w r2, r5, #7
    ldmia r0!, {r3, r4}
    stmia r2!, {r3, r4}
    strb r1, [r5, #14]
    ldr r0, =MAGIC
    str r0, [r5]
    mov r0, r5
    bl crc32
    str r0, [r5, #15]
    movs r0, #1
    strb r0, [r5, #19]
.Lsave_done:
    pop {r4, r5, lr}
    b.w shutdown_33828

.global buttonoff_then_shutdown
.thumb_func
buttonoff_then_shutdown:
    ldr r1, =REC
    movs r2, #0
    str r2, [r1]
    strb r2, [r1, #19]
    b.w shutdown_33828

.global disconnect_hook
.thumb_func
disconnect_hook:
    push {lr}
    bl invalidate
    ldr r1, =LIGHT
    ldrb r3, [r1, #0x0c]
    cmp r3, #0
    pop {pc}

.global wake_hook
.thumb_func
wake_hook:
    ldr r0, =POWER
    ldrb r0, [r0]
    cmp r0, #4
    bne .Lwake_skip
    ldr r1, =REC
    movs r2, #2
    strb r2, [r1, #19]
.Lwake_skip:
    dsb sy
    bx lr

crc32:
    push {r4, r5}
    movs r1, #1
    rsbs r1, r1, #0
    movs r2, #15
    ldr r5, =0xEDB88320
.Lcrc_outer:
    ldrb r3, [r0], #1
    eors r1, r3
    movs r4, #8
.Lcrc_inner:
    lsrs r1, r1, #1
    blo .Lcrc_nopoly
    eors r1, r5
.Lcrc_nopoly:
    subs r4, #1
    bne .Lcrc_inner
    subs r2, #1
    bne .Lcrc_outer
    mvns r0, r1
    pop {r4, r5}
    bx lr

.global restore_hook
.thumb_func
restore_hook:
    push {r4, r5, lr}
    ldr r5, =REC
    ldrb r0, [r5, #19]
    cmp r0, #2
    bne .Lrestore_fail
    ldr r0, [r5]
    ldr r1, =MAGIC
    cmp r0, r1
    bne .Lrestore_fail
    ldr r0, [r5, #4]
    lsls r0, r0, #8
    lsrs r0, r0, #8
    ldr r1, =HDR
    cmp r0, r1
    bne .Lrestore_fail
    ldrb r0, [r5, #7]
    subs r0, #1
    cmp r0, #4
    bhi .Lrestore_fail
    ldrb r0, [r5, #8]
    cmp r0, #4
    bhi .Lrestore_fail
    mov r0, r5
    bl crc32
    ldr r1, [r5, #15]
    cmp r0, r1
    bne .Lrestore_fail
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
    ldr r4, =LIGHT
    add.w r0, r5, #7
    add.w r2, r4, #0x48
    ldmia r0!, {r1, r3}
    stmia r2!, {r1, r3}
    ldrb r0, [r5, #14]
    strb r0, [r4, #0x0f]
    ldrb r0, [r5, #8]
    strb r0, [r4, #1]
    mov r0, r4
    bl connect_2caec
    b .Lrestore_exit
.Lrestore_fail:
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
.Lrestore_exit:
    pop {r4, r5, lr}
    b.w boot_cont_2d6ac

.ltorg
