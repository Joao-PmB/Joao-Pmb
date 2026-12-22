section .data
    LF        equ 10
    menu      db LF, "--- CALCULADORAA- ---", LF
              db "1 - Somar", LF
              db "2 - Subtrair", LF
              db "3 - Multiplicar", LF
              db "4 - Dividir", LF
              db "0 - Sair", LF
              db "Escolha uma opcao ae: "
    tam_menu  equ $ - menu

    msg_n1    db "Digite o primeiro numero amigo: "
    tam_n1    equ $ - msg_n1
    msg_n2    db "Digite o segundo numero amigo: "
    tam_n2    equ $ - msg_n2
    msg_res   db "Resultado: "
    tam_res   equ $ - msg_res
    msg_enc   db "Programa encerrado (para tentar de novo, só rodar o codigo outra vez)", LF
    tam_enc   equ $ - msg_enc

section .bss
    opcao     resb 2
    n1        resb 10
    n2        resb 10
    num1      dd 0
    num2      dd 0
    buffer    resb 12

section .text
    global _start

_start:

menu_loop:
    mov edx, tam_menu
    mov ecx, menu
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov edx, 2
    mov ecx, opcao
    mov ebx, 0
    mov eax, 3
    int 0x80

    mov al, [opcao]
    cmp al, '0'
    je fim_programa
    
    cmp al, '1'
    jl menu_loop
    cmp al, '4'
    jg menu_loop

    push eax

    mov edx, tam_n1
    mov ecx, msg_n1
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov edx, 10
    mov ecx, n1
    mov ebx, 0
    mov eax, 3
    int 0x80
    call string_to_int
    mov [num1], eax

    mov edx, tam_n2
    mov ecx, msg_n2
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov edx, 10
    mov ecx, n2
    mov ebx, 0
    mov eax, 3
    int 0x80
    call string_to_int
    mov [num2], eax

    pop eax
    mov ebx, [num1]
    mov edx, [num2]

    cmp al, '1'
    je op_soma
    cmp al, '2'
    je op_sub
    cmp al, '3'
    je op_mul
    cmp al, '4'
    je op_div

op_soma:
    add ebx, edx
    mov eax, ebx
    jmp mostrar_res
op_sub:
    sub ebx, edx
    mov eax, ebx
    jmp mostrar_res
op_mul:
    imul ebx, edx
    mov eax, ebx
    jmp mostrar_res
op_div:
    mov eax, ebx
    xor edx, edx
    div dword [num2]

mostrar_res:
    push eax
    mov edx, tam_res
    mov ecx, msg_res
    mov ebx, 1
    mov eax, 4
    int 0x80
    pop eax
    call imprimir_numero
    jmp menu_loop

fim_programa:
    mov edx, tam_enc
    mov ecx, msg_enc
    mov ebx, 1
    mov eax, 4
    int 0x80

    mov ebx, 0
    mov eax, 1
    int 0x80

string_to_int:
    xor eax, eax
    mov esi, ecx
.prox_digito:
    movzx edx, byte [esi]
    cmp dl, 10
    je .concluido
    sub dl, '0'
    imul eax, 10
    add eax, edx
    inc esi
    jmp .prox_digito
.concluir:
    ret

imprimir_numero:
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