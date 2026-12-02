/* SPDX-License-Identifier: Apache-2.0 */
.syntax unified
.arch armv7-a
.fpu neon
.text
.thumb
.macro algorithm_entry name, index
    .global \name
    .type \name, %function
    .thumb_func
\name:
    push {r0-r4, lr}
    vpush {d0-d7}
    movs r0, #\index
    bl pbam00_camera_algo_entry
    mov ip, r0
    vpop {d0-d7}
    pop {r0-r4, lr}
    bx ip
    .size \name, .-\name
.endm
algorithm_entry camAlgoConnect, 0
algorithm_entry camAlgoDisconnect, 1
algorithm_entry camAlgoInit, 2
algorithm_entry camAlgoSetParam, 3
algorithm_entry camAlgoProcess, 4
algorithm_entry camAlgoDeinit, 5
.section .note.GNU-stack,"",%progbits
