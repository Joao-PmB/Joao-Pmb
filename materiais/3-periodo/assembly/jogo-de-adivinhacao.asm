section .data
    LF          equ 10
    msg_inicio  db LF, "=== JOGO ADVINHACAO ===", LF
                db "Um numero de 1 a 9.", LF
                db "5 tentativas.", LF
    tam_inicio  equ $ - msg_inicio
    msg_palpite db LF, "palpite: "
    tam_palpite equ $ - msg_palpite
    msg_maior   db "Maior", LF
    tam_maior   equ $ - msg_maior
    msg_menor   db "Menor", LF
    tam_menor   equ $ - msg_menor
    msg_acerto  db "Acertou! Parabensssss", LF
    tam_acerto  equ $ - msg_acerto
    msg_perda   db "Perdeuu", LF
    tam_perda   equ $ - msg_perda

section .bss
    palpite     resb 2
    tentativas  resb 1
    numero      resb 1
    lixo        resb 1

section .text
    global _start

_start:
    ; gera numero aleatorio via time(NULL) % 9 + 1
    mov eax, 13
    xor ebx, ebx
    int 0x80
    xor edx, edx
    mov ecx, 9
    div ecx
    inc edx
    mov [numero], dl

    ; zera tentativas
    mov byte [tentativas], 0

    ; exibe mensagem inicial
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_inicio
    mov edx, tam_inicio
    int 0x80

game_loop:
    ; verifica se chegou em 5 tentativas
    mov al, [tentativas]
    cmp al, 5
    jge fim_perda

    ; incrementa tentativas
    inc byte [tentativas]

    ; pede palpite
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_palpite
    mov edx, tam_palpite
    int 0x80

    ; le palpite (1 digito + LF)
    mov eax, 3
    mov ebx, 0
    mov ecx, palpite
    mov edx, 2
    int 0x80

    ; converte char para numero
    mov al, [palpite]
    sub al, '0'

    ; compara com o numero secreto
    mov bl, [numero]
    cmp al, bl
    je fim_acerto
    jl diz_maior
    jg diz_menor

diz_maior:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_maior
    mov edx, tam_maior
    int 0x80
    jmp game_loop

diz_menor:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_menor
    mov edx, tam_menor
    int 0x80
    jmp game_loop

fim_acerto:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_acerto
    mov edx, tam_acerto
    int 0x80
    jmp sair

fim_perda:
    mov eax, 4
    mov ebx, 1
    mov ecx, msg_perda
    mov edx, tam_perda
    int 0x80

sair:
    mov eax, 1
    mov ebx, 0
    int 0x80
