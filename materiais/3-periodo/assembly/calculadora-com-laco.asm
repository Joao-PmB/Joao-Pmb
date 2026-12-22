section .data
    LF        equ 10
    menu      db LF, "---- CALCULADORA COM LAÇO ----", LF
              db "1 - Somar", LF
              db "2 - Subtrair", LF
              db "3 - Multiplicar", LF
              db "4 - Dividir", LF
              db "0 - Sair", LF
              db "Escolha uma opcao: "
    tam_menu  equ $ - menu
    msg_n1    db "Digite o n1 ai: "
    tam_n1    equ $ - msg_n1
    msg_n2    db "Digite o n2 aq: "
    tam_n2    equ $ - msg_n2
    msg_res   db "Resultado: "
    tam_res   equ $ - msg_res
    msg_enc   db "Programa encerrado com sucesso!", LF
    tam_enc   equ $ - msg_enc

section .bss
    opcao     resb 2
    n1        resb 2
    n2        resb 2
    num1      resd 1
    num2      resd 1
    buffer    resb 12

section .text
    global _start

_start:
menu_loop:
    mov eax, 4
    mov ebx, 1
    mov ecx, menu
    mov edx, tam_menu
    int 0x80

    mov eax, 3
    mov ebx, 0
    mov ecx, opcao
    mov edx, 2
    int 0x80

    mov al, [opcao]

    cmp al, '0'
    je fim_programa
    cmp al, '1'
    jl menu_loop
    cmp al, '4'
    jg menu_loop

    push eax

    mov eax, 4
    mov ebx, 1
    mov ecx, msg_n1
    mov edx, tam_n1
    int 0x80

    mov eax, 3
    mov ebx, 0
    mov ecx, n1
    mov edx, 2
    int 0x80

    call string_to_int
    mov [num1], eax

    mov eax, 4
    mov ebx, 1
    mov ecx, msg_n2
    mov edx, tam_n2
    int 0x80

    mov eax, 3
    mov ebx, 0
    mov ecx, n2
    mov edx, 2
    int 0x80

    call string_to_int
    mov [num2], eax

    pop eax

    mov ebx, [num1]
    mov ecx, [num2]

    cmp al, '1'
    je op_soma
    cmp al, '2'
    je op_sub
    cmp al, '3'
    je op_mul
    cmp al, '4'
    je op_div

op_soma:
    add ebx, ecx
    mov eax, ebx
    jmp mostrar_res

op_sub:
    sub ebx, ecx
    mov eax, ebx
    jmp mostrar_res

op_mul:
    imul ebx, ecx
    mov eax, ebx
    jmp mostrar_res

op_div:
    mov eax, ebx
    xor edx, edx
    div ecx
    jmp mostrar_res

mostrar_res:
    push eax

    mov eax, 4
    mov ebx, 1
    mov ecx, msg_res
    mov edx, tam_res
    int 0x80

    pop eax
    call imprimir_numero

    jmp menu_loop

fim_programa:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_enc
    mov edx, tam_enc
    int 0x80

    mov eax, 1
    mov ebx, 0
    int 0x80

string_to_int:
    xor eax, eax
    mov esi, ecx
.prox_digito:
    movzx edx, byte [esi]
    cmp dl, 10
    je .concluido
    cmp dl, 13
    je .concluido
    cmp dl, 0
    je .concluido
    sub dl, '0'
    imul eax, 10
    add eax, edx
    inc esi
    jmp .prox_digito
.concluido:
    ret

imprimir_numero:
    mov edi, buffer + 11
    mov byte [edi], LF
    dec edi
    mov ebx, 10
.converte:
    xor edx, edx
    div ebx
    add dl, '0'
    mov [edi], dl
    dec edi
    test eax, eax
    jnz .converte
    inc edi
    mov edx, buffer + 12
    sub edx, edi
    mov eax, 4
    mov ebx, 1
    mov ecx, edi
    int 0x80
    ret
