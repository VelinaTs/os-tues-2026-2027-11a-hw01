default rel

section .data
    number db "0099", 0
    buffer times 20 db 0

section .text
    global _start

parse:
xor rax, rax
.loop:
    movzx rcx, byte [rsi]
    cmp rcx, 0
    je .done
    sub rcx, '0'
    imul rax, 10
    add rax, rcx
    inc rsi
    jmp .loop
.done:
    ret

print:
    mov rcx, 10
    lea rsi, [buffer + 19]
    mov byte [rsi], 0

.convert:
    xor rdx, rdx
    div rcx
    add dl, '0'
    dec rsi
    mov [rsi], dl
    test rax, rax
    jnz .convert

    mov rdx, buffer
    add rdx, 20
    sub rdx, rsi
    dec rdx

    mov rax, 1
    mov rdi, 1
    syscall
    ret

_start:
    mov rsi, number
    call parse

    inc rax

    call print

    mov rax, 60
    mov rdi, 0
    syscall
