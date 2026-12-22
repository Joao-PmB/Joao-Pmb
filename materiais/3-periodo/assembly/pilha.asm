section .data
    LF        equ 10
    n1        dd 20
    n2        dd 5
    
    msg_div   db "Resultado da Divisao: "
    tam_div   equ $ - msg_div
    msg_mul   db "Resultado da Multiplicacao: "
    tam_mul   equ $ - msg_mul
    msg_sub   db "Resultado da Subtracao: "
    tam_sub   equ $ - msg_sub
    msg_soma  db "Resultado da Soma: "
    tam_soma  equ $ - msg_soma

section .bss
    buffer    resb 12

section .text
    global _start

_start:
    mov eax, [n1] ;os num q eu setei la em cima, teste com 20 e o 5
    mov ebx, [n2]
    call func_somar
    push eax

    mov eax, [n1]
    mov ebx, [n2]
    call func_subtrair
    push eax

    mov eax, [n1]
    mov ebx, [n2]
    call func_multiplicar
    push eax

    mov eax, [n1]
    mov ebx, [n2]
    call func_dividir
    push eax

    pop eax
    mov ecx, msg_div
    mov edx, tam_div
    call imprimir_resultado

    pop eax
    mov ecx, msg_mul
    mov edx, tam_mul
    call imprimir_resultado

    pop eax
    mov ecx, msg_sub
    mov edx, tam_sub
    call imprimir_resultado

    pop eax
    mov ecx, msg_soma
    mov edx, tam_soma
    call imprimir_resultado

    mov ebx, 0
    mov eax, 1
    int 0x80

func_somar:
    add eax, ebx
    ret

func_subtrair:
    sub eax, ebx
    ret

func_multiplicar:
    imul eax, ebx
    ret

func_dividir:
    xor edx, edx
    div ebx
    ret

imprimir_resultado:
    push eax
    mov ebx, 1
    mov eax, 4
    int 0x80

    pop eax
    mov edi, buffer + 10
    mov byte [edi], LF
    mov ebx, 10
.converte:
    dec edi
    xor edx, edx
    div ebx
    add dl, '0'
    mov [edi], dl
    test eax, eax
    jnz .converte

    mov edx, buffer + 11
    sub edx, edi
    mov ecx, edi
    mov ebx, 1
    mov eax, 4
    int 0x80
    ret