.syntax unified
.thumb
.section .text.far,"ax",%progbits

.equ LIGHT,      0x200066C0
.equ MAIN_CH,    0x200075F8
.equ SECOND_CH,  0x20007574
.equ POWER,      0x2000767C
.equ REC,        0x20009700
.equ WORK,       0x20009720
.equ SCRATCH,    0x2000A000
.equ PAGE36_ADDR, 0x36000
.equ MAGIC,      0x3830354C
.equ HDR,        0x00211401

/* ------------------------------------------------------------------ */
/* Sleep save: strict live-membership checks, then 20-byte record.     */
/* ------------------------------------------------------------------ */
.global save_then_shutdown
.thumb_func
save_then_shutdown:
    b save_then_shutdown_v2
    ldr r5, =REC
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
    ldr r4, =LIGHT
    ldrb r0, [r4, #0x0c]        @ live index
    subs r1, r0, #1
    cmp r1, #4
    bhi .Lsave_done
    ldrb r1, [r4, #0x48]        @ last page 0x21 index
    cmp r0, r1
    bne .Lsave_done
    ldrb r1, [r4, #1]           @ sub-light count
    cmp r1, #4
    bhi .Lsave_done
    @ ID/type mirror must match accepted page 0x21 payload
    ldrh r1, [r4, #0x3c]
    ldrh r2, [r4, #0x4c]
    cmp r1, r2
    bne .Lsave_done
    ldrb r1, [r4, #0x3e]
    ldrb r2, [r4, #0x4e]
    cmp r1, r2
    bne .Lsave_done
    @ Expected shared channel must be open (state 3) and the other
    @ shared channel must be closed (state 0), rejecting mixed-role states.
    cmp r0, #1
    bne .Lsave_sec
    ldr r1, =MAIN_CH
    ldr r2, =SECOND_CH
    b .Lsave_state
.Lsave_sec:
    ldr r1, =SECOND_CH
    ldr r2, =MAIN_CH
.Lsave_state:
    ldrb r3, [r1, #2]
    cmp r3, #3
    bne .Lsave_done
    ldrb r3, [r2, #2]
    cmp r3, #0
    bne .Lsave_done
    @ Must have an accepted sequence tracked this boot/after restore and
    @ no unconfirmed live reassignment pending.
    ldr r1, =WORK
    ldrb r2, [r1, #1]
    cmp r2, #1
    bne .Lsave_done
    ldrb r2, [r1, #2]
    cmp r2, #0
    bne .Lsave_done
    @ Header + copy 8 bytes L+0x48..0x4F -> record 7..14.
    ldr r0, =HDR
    str r0, [r5, #4]
    add.w r0, r4, #0x48
    add.w r2, r5, #7
    ldmia r0!, {r3, r4}
    stmia r2!, {r3, r4}
    @ Overwrite offset 14 with the accepted sequence, not echoed L+0x0F.
    ldr r1, =WORK
    ldrb r0, [r1, #0]
    strb r0, [r5, #14]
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

/* ------------------------------------------------------------------ */
/* Button-off transition: invalidate then shutdown.                    */
/* ------------------------------------------------------------------ */
.global buttonoff_then_shutdown
.thumb_func
buttonoff_then_shutdown:
    b save_then_shutdown_v2
    bl invalidate
    pop {r3}
    mov lr, r3
    b.w shutdown_33828

/* ------------------------------------------------------------------ */
/* Inbound page 0x20 disconnect: invalidate, reproduce ldrb/cmp.       */
/* ------------------------------------------------------------------ */
.global disconnect_hook
.thumb_func
disconnect_hook:
    push {lr}
    bl invalidate
    ldr r1, =LIGHT
    ldrb r3, [r1, #0x0c]
    cmp r3, #0
    pop {r2}
    mov lr, r2
    bx lr

/* ------------------------------------------------------------------ */
/* BLE W 0x13 user reset: invalidate + dsb, then stock AIRCR path.     */
/* ------------------------------------------------------------------ */
.global reset_hook
.thumb_func
reset_hook:
    push {lr}
    bl invalidate
    pop {r3}
    mov lr, r3
    dsb sy
    bx lr

/* ------------------------------------------------------------------ */
/* Wake reset: mark marker 2 only when power state is sleep (4).       */
/* ------------------------------------------------------------------ */
.global wake_hook
.thumb_func
wake_hook:
    ldr r0, =POWER
    b wake_hook_v2
    cmp r0, #4
    bne .Lwake_skip
    ldr r1, =REC
    movs r2, #2
    strb r2, [r1, #19]
.Lwake_skip:
    dsb sy
    bx lr

/* ------------------------------------------------------------------ */
/* Accepted page 0x22 (supported mode path 0x2CA5A): track seq.        */
/* ------------------------------------------------------------------ */
.global accepted_seq_hook
.thumb_func
accepted_seq_hook:
    ldrb r2, [r4, #0x52]
    ldr r1, =WORK
    movs r3, #1
    strb r2, [r1, #0]
    strb r3, [r1, #1]
    b.w apply_mode_2e000

/* ------------------------------------------------------------------ */
/* Accepted page 0x21 connect (0x2CAEE): track connect sequence.       */
/* ------------------------------------------------------------------ */
.global connect_seq_hook
.thumb_func
connect_seq_hook:
    b.w connect_seq_hook_v2
    ldr r3, =WORK
    movs r1, #1
    strb r2, [r3, #0]
    strb r1, [r3, #1]
    ldrb r2, [r0, #0x0c]        @ old live index before stock update
    cbz r2, .Lconn_clean
    movs r2, #1
    strb r2, [r3, #2]           @ reassignment pending invalidation
    ldr r2, =REC
    movs r1, #0
    str r1, [r2]
    strb r1, [r2, #19]
    b .Lconn_done
.Lconn_clean:
    movs r2, #0
    strb r2, [r3, #2]
.Lconn_done:
    ldrb r1, [r0, #0x48]
    bx lr

/* ------------------------------------------------------------------ */
/* Invalidate record and accepted-sequence validity.                   */
/* Uses only r1/r2 so timeout_hook can keep original LR in r3.         */
/* ------------------------------------------------------------------ */
invalidate:
    ldr r1, =REC
    movs r2, #0
    str r2, [r1]
    strb r2, [r1, #19]
    ldr r1, =WORK
    strb r2, [r1, #1]
    strb r2, [r1, #2]
    bx lr

/* ------------------------------------------------------------------ */
/* CRC-32 (zlib/nRF5 poly 0xEDB88320) over 15 bytes.                   */
/* ------------------------------------------------------------------ */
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

/* ------------------------------------------------------------------ */
/* Restore: validate, consume, rebuild fields/shared channel WITHOUT   */
/* stock 0x2CAEC's page-0x12 connect-response side effect, then        */
/* tail-call stock 0x2D6AC.                                            */
/* ------------------------------------------------------------------ */
.global restore_hook
.thumb_func
restore_hook:
    push {r4, r5, r6, lr}
    ldr r5, =REC
    ldr r1, =WORK
    movs r0, #0
    strb r0, [r1, #1]
    strb r0, [r1, #2]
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
    @ Consume before publication.
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
    @ Accepted seq work variable; clear reassignment-dirty flag.
    ldr r1, =WORK
    ldrb r0, [r5, #14]
    strb r0, [r1, #0]
    movs r0, #1
    strb r0, [r1, #1]
    movs r0, #0
    strb r0, [r1, #2]
    ldr r4, =LIGHT
    @ Copy record offsets 7..13 -> L+0x48..0x4E.
    add.w r0, r5, #7
    add.w r2, r4, #0x48
    ldmia r0!, {r1, r3}
    stmia r2!, {r1, r3}
    ldrb r0, [r5, #14]
    strb r0, [r4, #0x0f]
    @ Sub-light count applies to main (index 1) only; secondary live
    @ count stays zero as in stock page-0x21 handling.
    ldrb r0, [r5, #7]
    cmp r0, #1
    bne .Lrestore_sec_count
    ldrb r0, [r5, #8]
    b .Lrestore_store_count
.Lrestore_sec_count:
    movs r0, #0
.Lrestore_store_count:
    strb r0, [r4, #1]
    @ Rebuild index/mirror/ID/type from L+0x48..0x4E.
    ldrb r0, [r4, #0x48]
    strb r0, [r4, #0x0c]
    strb r0, [r4, #0x30]
    ldrh r1, [r4, #0x4c]
    strh r1, [r4, #0x3c]
    ldrb r1, [r4, #0x4e]
    strb r1, [r4, #0x3e]
    @ Initialize four 7-byte status slots from fresh state.
    movs r1, #0
.Lstatus_loop:
    rsb r2, r1, r1, lsl #3
    add r2, r4
    ldr r3, [r4, #0x0c]
    str r3, [r2, #0x13]
    ldrh r3, [r4, #0x10]
    strh r3, [r2, #0x17]
    ldrb r3, [r4, #0x12]
    strb r3, [r2, #0x19]
    adds r1, #1
    uxtb r1, r1
    cmp r1, #4
    blo .Lstatus_loop
    @ Open shared channel: main 0x2CB78 / secondary 0x2CC34.
    ldrb r0, [r4, #0x0c]
    ldr r1, [r4, #0x4c]
    cmp r0, #1
    bne .Lopen_secondary
    bl open_main_2cb78
    b .Lrestore_exit
.Lopen_secondary:
    bl open_secondary_2cc34
.Lrestore_exit:
    pop {r4, r5, r6, lr}
    b.w boot_cont_2d6ac
.Lrestore_fail:
    ldr r1, =REC
    movs r0, #0
    str r0, [r1]
    strb r0, [r1, #19]
    ldr r1, =WORK
    strb r0, [r1, #1]
    strb r0, [r1, #2]
    pop {r4, r5, r6, lr}
    b.w boot_cont_2d6ac


/* ------------------------------------------------------------------ */
/* installer_entry: final-session loader located in page 0x36.         */
/* Copies stock pages 0x2C/0x2D/0x2F to scratch, applies the patch      */
/* table filled by the builder, erases/writes/verifies each page, then */
/* resets. Called from the final Q26 ROP chain after page 0x36 has been */
/* incrementally staged.                                               */
/* ------------------------------------------------------------------ */
.global installer_entry
.thumb_func
installer_entry:
    b.w installer_entry_v2
    @ Dead historical body retained below to keep earlier literal layout exact.
    bl sdh_disable_313ac
    cmp r0, #0
    bne .Linst_halt
    ldr r4, =patch_table
    ldr r5, [r4]
    add r4, #4
.Linst_page:
    ldr r7, [r4]                @ page address
    ldr r8, [r4, #4]            @ entry count
    add r4, #8
    ldr r0, =SCRATCH
    mov r1, r7
    movs r2, #1
    lsls r2, r2, #12
    bl block_copy_26464
.Linst_entry:
    cmp r8, #0
    beq .Linst_entries_done
    ldrh r0, [r4]               @ scratch offset
    ldrh r1, [r4, #2]           @ byte length
    ldr r2, [r4, #4]            @ little-endian value
    add r4, #8
    ldr r3, =SCRATCH
    add r3, r0
.Linst_bytes:
    strb r2, [r3]
    adds r3, #1
    lsrs r2, r2, #8
    subs r1, #1
    bne .Linst_bytes
    subs r8, #1
    b .Linst_entry
.Linst_entries_done:
    movs r8, #2                 @ two attempts per page
.Linst_attempt:
    mov r0, r7
    lsrs r0, r0, #12
    svc #0x28                   @ page erase (synchronous after SD disable)
    cmp r0, #0
    bne .Linst_retry
    mov r0, r7
    ldr r1, =SCRATCH
    movs r2, #1024
    svc #0x29                   @ word write (synchronous after SD disable)
    cmp r0, #0
    bne .Linst_retry
    mov r0, r7
    ldr r1, =SCRATCH
    movs r6, #1024
.Linst_verify:
    ldr r3, [r0], #4
    ldr r2, [r1], #4
    cmp r3, r2
    bne .Linst_retry
    subs r6, #1
    bne .Linst_verify
    b .Linst_next_page
.Linst_retry:
    subs r8, #1
    bne .Linst_attempt
    b .Linst_halt
.Linst_next_page:
    subs r5, #1
    bne .Linst_page
    @ Clear retained membership/sequence state on a fresh install.
    ldr r1, =REC
    movs r0, #0
    str r0, [r1]
    strb r0, [r1, #19]
    ldr r1, =WORK
    strb r0, [r1, #1]
    @ AIRCR SYSRESETREQ
    dsb sy
    ldr r0, =0xE000ED0C
    ldr r1, =0x05FA0004
    str r1, [r0]
    dsb sy
.Linst_halt:
    b .Linst_halt

/* 108-byte patch table filled by tools/build_nrf_membership_v2.py:
 *  u32 page_count (3)
 *  3 x {u32 page_addr, u32 entry_count}
 *  entries: 10 x {u16 offset, u16 len, u32 value}
 */
.balign 4
.global patch_table
patch_table:
    .space 108

.ltorg

/* ------------------------------------------------------------------ */
/* v2 installer wrapper: verify staged page 0x36 CRC32 against r0      */
/* (expected manifest constant passed by final jump chain) before     */
/* touching any app page. On mismatch halt without flash ops/reset.    */
/* ------------------------------------------------------------------ */
.balign 4
installer_entry_v2:
    push {r4, r5, r6, r7, r8, lr}
    mov r7, r0
    bl crc32_page36
    cmp r0, r7
    bne .Linst2_halt
    bl sdh_disable_313ac
    cmp r0, #0
    bne .Linst2_halt
    ldr r4, =patch_table
    ldr r5, [r4]
    add r4, #4
.Linst2_page:
    ldr r7, [r4]
    ldr r8, [r4, #4]
    add r4, #8
    ldr r0, =SCRATCH
    mov r1, r7
    movs r2, #1
    lsls r2, r2, #12
    bl block_copy_26464
.Linst2_entry:
    cmp r8, #0
    beq .Linst2_entries_done
    ldrh r0, [r4]
    ldrh r1, [r4, #2]
    ldr r2, [r4, #4]
    add r4, #8
    ldr r3, =SCRATCH
    add r3, r0
.Linst2_bytes:
    strb r2, [r3]
    adds r3, #1
    lsrs r2, r2, #8
    subs r1, #1
    bne .Linst2_bytes
    subs r8, #1
    b .Linst2_entry
.Linst2_entries_done:
    movs r8, #2
.Linst2_attempt:
    mov r0, r7
    lsrs r0, r0, #12
    svc #0x28
    cmp r0, #0
    bne .Linst2_retry
    mov r0, r7
    ldr r1, =SCRATCH
    movs r2, #1024
    svc #0x29
    cmp r0, #0
    bne .Linst2_retry
    mov r0, r7
    ldr r1, =SCRATCH
    movs r6, #1024
.Linst2_verify:
    ldr r3, [r0], #4
    ldr r2, [r1], #4
    cmp r3, r2
    bne .Linst2_retry
    subs r6, #1
    bne .Linst2_verify
    b .Linst2_next_page
.Linst2_retry:
    subs r8, #1
    bne .Linst2_attempt
    b .Linst2_halt
.Linst2_next_page:
    subs r5, #1
    bne .Linst2_page
    ldr r1, =REC
    movs r0, #0
    str r0, [r1]
    strb r0, [r1, #19]
    ldr r1, =WORK
    strb r0, [r1, #1]
    dsb sy
    ldr r0, =0xE000ED0C
    ldr r1, =0x05FA0004
    str r1, [r0]
    dsb sy
.Linst2_halt:
    b .Linst2_halt

crc32_page36:
    push {r4, r5}
    ldr r0, =PAGE36_ADDR
    movs r1, #1
    rsbs r1, r1, #0
    ldr r2, =0x1000
    ldr r5, =0xEDB88320
.Lcrcpg_outer:
    ldrb r4, [r0], #1
    eors r1, r4
    movs r3, #8
.Lcrcpg_inner:
    lsrs r1, r1, #1
    bcc .Lcrcpg_nopoly
    eors r1, r5
.Lcrcpg_nopoly:
    subs r3, #1
    bne .Lcrcpg_inner
    subs r2, #1
    bne .Lcrcpg_outer
    mvns r0, r1
    pop {r4, r5}
    bx lr

.ltorg

/* ------------------------------------------------------------------ */
/* Relaxed/reassignment-safe v2 save and connect hooks. Appended after */
/* existing code so all hook-target addresses and app images stay      */
/* unchanged; restaging only page-0x36 words is sufficient.            */
/* ------------------------------------------------------------------ */
.balign 4
save_then_shutdown_v2:
    push {r4, r5, lr}
    ldr r5, =REC
    movs r0, #0
    str r0, [r5]
    strb r0, [r5, #19]
    ldr r4, =LIGHT
    ldrb r0, [r4, #0x0c]        @ live index 1..5
    subs r1, r0, #1
    cmp r1, #4
    bhi .Lsave2_done
    ldrb r1, [r4, #0x48]        @ accepted page-0x21 index
    cmp r0, r1
    bne .Lsave2_done
    ldr r1, =WORK
    ldrb r2, [r1, #2]           @ reassignment dirty must be 0
    cmp r2, #0
    bne .Lsave2_done
    ldrb r2, [r1, #1]           @ use accepted seq if valid else L+0x0F fallback
    cmp r2, #1
    bne .Lsave2_fallback_seq
    ldrb r2, [r1, #0]
    b .Lsave2_seq_ready
.Lsave2_fallback_seq:
    ldrb r2, [r4, #0x0f]
.Lsave2_seq_ready:
    ldr r0, =HDR
    str r0, [r5, #4]
    add.w r0, r4, #0x48
    add.w r1, r5, #7
    ldmia r0!, {r3, r4}
    stmia r1!, {r3, r4}
    strb r2, [r5, #14]
    ldr r0, =MAGIC
    str r0, [r5]
    mov r0, r5
    bl crc32
    str r0, [r5, #15]
    movs r0, #1
    strb r0, [r5, #19]
.Lsave2_done:
    pop {r4, r5, lr}
    b.w shutdown_33828

.balign 4
connect_seq_hook_v2:
    ldrb r2, [r0, #0x4a]
    ldr r3, =WORK
    movs r1, #1
    strb r2, [r3, #0]
    strb r1, [r3, #1]
    ldrb r2, [r0, #0x0c]        @ old live index
    cbz r2, .Lconn2_clean
    @ Compare new payload (already at L+0x48..4E) with old live mirror.
    ldrb r1, [r0, #0x48]
    cmp r1, r2
    bne .Lconn2_diff
    ldrh r1, [r0, #0x4c]
    ldrh r2, [r0, #0x3c]
    cmp r1, r2
    bne .Lconn2_diff
    ldrb r1, [r0, #0x4e]
    ldrb r2, [r0, #0x3e]
    cmp r1, r2
    bne .Lconn2_diff
    @ Identical re-assertion: preserve existing dirty state.
    b .Lconn2_done
.Lconn2_diff:
    movs r2, #1
    strb r2, [r3, #2]           @ real reassignment: dirty, clear record
    ldr r2, =REC
    movs r1, #0
    str r1, [r2]
    strb r1, [r2, #19]
    b .Lconn2_done
.Lconn2_clean:
    movs r2, #0
    strb r2, [r3, #2]
.Lconn2_done:
    ldrb r1, [r0, #0x48]
    bx lr

.ltorg

.balign 4
wake_hook_v2:
    ldr r0, =POWER
    ldrb r0, [r0]
    cmp r0, #4
    beq .Lwake2_mark
    cmp r0, #3
    bne .Lwake2_skip
.Lwake2_mark:
    ldr r1, =REC
    movs r2, #2
    strb r2, [r1, #19]
.Lwake2_skip:
    dsb sy
    bx lr

.ltorg
