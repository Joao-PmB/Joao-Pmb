section .data
    msgA    db "n1: ", 0
    tamA    equ $-msgA
    msgB    db "n2: ", 0
    tamB    equ $-msgB
    lbl_s   db "Soma: ", 0
    tam_s   equ $-lbl_s
    lbl_sub db "Sub: ", 0
    tam_sub equ $-lbl_sub
    lbl_mul db "Mult: ", 0
    tam_mul equ $-lbl_mul
    lbl_div db "Div: ", 0
    tam_div equ $-lbl_div
    LF      equ 10

section .bss
    bufA    resb 10
    bufB    resb 10
    bufOut  resb 20

section .text

global _start

_start:
    ; lendo  o N1
    mov edx, tamA
    mov ecx, msgA
    call exibir

    mov edx, 10
    mov ecx, bufA
    mov ebx, 0
    mov eax, 3
    int 0x80

    ; lendo o N2
    mov edx, tamB
    mov ecx, msgB
    call exibir

    mov edx, 10
    mov ecx, bufB
    mov ebx, 0
    mov eax, 3
    int 0x80

    ; converte A e B
    mov ecx, bufA
    call str_to_int
    mov edi, eax

    mov ecx, bufB
    call str_to_int
    mov esi, eax

    ; somando
    mov edx, tam_s
    mov ecx, lbl_s
    call exibir

    mov eax, edi
    add eax, esi
    call int_to_str
    call exibir

    ; subtracao
    mov edx, tam_sub
    mov ecx, lbl_sub
    call exibir

    mov eax, edi
    sub eax, esi
    call int_to_str
    call exibir

    ; multiplicacao
    mov edx, tam_mul
    mov ecx, lbl_mul
    call exibir

    mov eax, edi
    imul eax, esi
    call int_to_str
    call exibir

    ; div
    mov edx, tam_div
    mov ecx, lbl_div
    call exibir

    mov eax, edi
    xor edx, edx
    div esi
    call int_to_str
    call exibir

fim:
    ; encerrando
    mov ebx, 0
    mov eax, 1
    int 0x80