.hidden a5_guard_call
// SPDX-License-Identifier: Apache-2.0
.text
.global a5_guard_call
.type a5_guard_call,%function
a5_guard_call:
 stp x19, x20, [sp, #-32]!
 stp x21, x30, [sp, #16]
 mov x19, x18
 mov x20, x2
 mov x16, x0
 mov x17, x1
 ldp x0, x1, [x17]
 ldp x2, x3, [x17, #16]
 ldp x4, x5, [x17, #32]
 blr x16
 stp x19, x18, [x20]
 mov x18, x19
 ldp x21, x30, [sp, #16]
 ldp x19, x20, [sp], #32
 ret
.size a5_guard_call, .-a5_guard_call
.section .note.GNU-stack,"",%progbits
