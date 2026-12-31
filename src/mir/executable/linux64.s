# Linux x86-64. Private stack calling convention. r15 = initial rsp,
# r14 = recursion depth. No libc, dynamic loader, or executable stack.
.intel_syntax noprefix
.section .note.GNU-stack,"",@progbits
.text
.global _start
_start:
    mov r15, rsp
    lea r13, [rsp-4194304]  # private frame budget, including arguments
    xor r14d, r14d
    call bf_main
    mov edi, eax
.Lexit:
    mov eax, 60
    syscall
    ud2
# Write all bytes at rsi, retry EINTR. Propagate a failed write as exit 101.
.Lstdout:
    mov edi, 1
.Lwrite:
    test rdx,rdx
    jz .Ldone
    mov eax,1
    syscall
    cmp rax,-4
    je .Lwrite
    test rax,rax
    jle .Lfatal
    add rsi,rax
    sub rdx,rax
    jmp .Lwrite
.Ldone:
    ret
.Lfatal:
    mov edi,101
    jmp .Lexit
# Convert the magnitude as unsigned, including -2^63.
.Ldecimal:
    sub rsp,32
    lea rsi,[rsp+32]
    mov r8,rax
    test rax,rax
    jns 1f
    neg rax
1:
    mov ecx,10
2:
    xor edx,edx
    div rcx
    add dl,48
    dec rsi
    mov [rsi],dl
    test rax,rax
    jnz 2b
    test r8,r8
    jns 3f
    dec rsi
    mov byte ptr [rsi],45
3:
    lea rdx,[rsp+32]
    sub rdx,rsi
    call .Lstdout
    add rsp,32
    ret
# rax = nonnegative index, rdx = fallback. C locale leading whitespace,
# optional sign, at least one digit, no trailing bytes. CF indicates failure.
.Larg:
    lea rcx,[rax+1]
    cmp rcx,[r15]
    jb 1f
    mov rax,rdx
    clc
    ret
1:
    mov rsi,[r15+8+rcx*8]
    xor ecx,ecx
    xor eax,eax
2:
    movzx edx,byte ptr [rsi]
    cmp dl,32
    je 3f
    sub edx,9
    cmp edx,4
    ja 4f
3:
    inc rsi
    jmp 2b
4:
    cmp byte ptr [rsi],45
    sete cl
    je 5f
    cmp byte ptr [rsi],43
    jne 6f
5:
    inc rsi
6:
    movzx edx,byte ptr [rsi]
    sub edx,48
    cmp edx,9
    ja 9f
    imul rax,rax,10
    add rax,rdx
    lea r8,[rcx+2147483647]
    cmp rax,r8
    ja 9f
    inc rsi
    cmp byte ptr [rsi],0
    jne 6b
    test ecx,ecx
    jz 7f
    neg rax
7:
    clc
    ret
9:
    stc
    ret
# NUL-terminated UTF-8 strings, unsigned lexicographic ordering.
.Lstrcmp:
    movzx eax,byte ptr [rsi]
    movzx edx,byte ptr [rdi]
    sub eax,edx
    jne 1f
    test edx,edx
    je 1f
    inc rsi
    inc rdi
    jmp .Lstrcmp
1:
    test eax,eax
    ret

# Anonymous storage for arrays and owned text. Input length in rsi.
# Return zero for an empty array. The sign flag distinguishes mmap errors.
.Lmap:
    xor eax,eax
    test rsi,rsi
    jz 1f
    mov eax,9
    xor edi,edi
    mov edx,3
    mov r10d,34
    mov r8,-1
    xor r9d,r9d
    syscall
    test rax,rax
1:  ret
