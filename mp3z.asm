
; MP3Z - Windows x86-64
; NASM
; Interface Win32 + reprodução MCI

default rel

global main

extern GetModuleHandleA
extern ExitProcess
extern RegisterClassExA
extern CreateWindowExA
extern DefWindowProcA
extern GetMessageA
extern TranslateMessage
extern DispatchMessageA
extern PostQuitMessage
extern LoadCursorA
extern GetOpenFileNameA
extern SendMessageA

extern mciSendStringA

section .data

className db "MP3Z_WINDOW",0
windowTitle db "MP3Z - Assembly",0

labelText db "Nenhuma musica.",0

btnOpen db "Abrir",0
btnPlay db "Play",0
btnPause db "Pause",0
btnStop db "Stop",0

filterMP3 db "MP3 Files",0,"*.mp3",0
          db "All Files",0,"*.*",0,0

mciOpen db "open ",0
mciType db " type mpegvideo alias music",0
mciPlay db "play music",0
mciPause db "pause music",0
mciStop db "stop music",0
mciClose db "close music",0

section .bss

hInstance resq 1
hwndMain resq 1
msg resb 48

filename resb 260
command resb 512

ofn resb 152

section .text

main:

    sub rsp, 40

    xor ecx, ecx
    call GetModuleHandleA
    mov [hInstance], rax

    ; Registrar classe
    ; Criacao da janela principal

    mov rcx, 0
    mov rdx, className
    mov r8, windowTitle
    mov r9d, 0x00CF0000

    call CreateWindowExA

    mov [hwndMain], rax

    ; Loop principal

message_loop:

    lea rcx, [msg]
    xor edx, edx
    xor r8d, r8d
    xor r9d, r9d

    call GetMessageA

    test eax, eax
    jle exit_program

    lea rcx, [msg]
    call TranslateMessage

    lea rcx, [msg]
    call DispatchMessageA

    jmp message_loop

exit_program:

    xor ecx, ecx
    call ExitProcess

section .data

windowClassSize dd 80
