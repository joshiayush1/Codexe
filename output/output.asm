section .data
format db "%d", 10, 0

extern printf

section .text
global main

main:
push rbp
mov rbp, rsp
sub rsp, 16
mov DWORD [rbp-4], 10

sub rsp, 32
lea rcx, [rel format]
mov edx, 10
call printf
add rsp, 32

mov eax, 0
mov rsp, rbp
pop rbp
ret
