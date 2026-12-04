// SPDX-License-Identifier: Apache-2.0
// A5 diagnostic fallback after a recorded orderly shutdown stall.
// AArch64 syscall numbers come from asm-generic/unistd.h; reboot constants
// from linux/reboot.h. No BCB or partition writes. Sync before RESTART2.
.text
.global _start
.type _start, %function
_start:
    mov x8, #81
    svc #0
    movz x0, #0xdead
    movk x0, #0xfee1, lsl #16
    movz x1, #0x1969
    movk x1, #0x2812, lsl #16
    movz x2, #0xc3d4
    movk x2, #0xa1b2, lsl #16
    adr x3, recovery
    mov x8, #142
    svc #0
    // A successful reboot does not return. Preserve errno as the exit status.
    neg x0, x0
    mov x8, #93
    svc #0
.section .rodata
recovery: .asciz "recovery"
.section .note.GNU-stack,"",%progbits
