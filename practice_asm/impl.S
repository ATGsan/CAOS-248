.intel_syntax noprefix
.section .note.GNU-stack
.section .text


.global solve
solve:
    mov rcx, 0 # положили 0 в rcx
    add rcx, rsi # добавили коэффициент b к rcx (rcx = b)
    
    push rdx
    mov rax, rsi
    imul rcx                # умножили rcx на b (rcx = b^2)
    mov rcx, rax
    pop rdx

    mov r9, rdx
    push rdx
    mov rax, rdi
    imul r9                # в rdx лежало c, стало rdx = a * c
    mov rdx, rax
    pop rax

    mov rax, 4
    imul rdx                # в rdx лежало a*c, стало rdx = 4 * a * c
    mov rdx, rax
     
    sub rcx, rdx # в rcx лежит дискриминант
    push rdi # положили на стэк коэффициент a
    mov rdi, rcx # положили в rdi дискриминант
    call get_root # извлекли корень, по calling conventions результат лежит в rax
    mov rcx, rax # положили обратно в rcx корень из дискриминанта
    pop rdi # вернули значение a обратно в rdi со стэка
    
    mov rax, -1
    imul rsi                # в rsi лежал b, сделали чтобы в rsi лежал -b
    mov rsi, rax
    mov rax, 0 # занулили регистр rax
    add rax, rsi # добавили в rax -b (rax = -b)
    add rax, rcx # добавили в rax корень из дискриминанта (rax = -b + \sqrt{D})
    
    push rax
    mov rax, 2
    imul rdi
    mov rdi, rax
    pop rax
    cqo
    idiv rdi # делим на 2*a
    ret # на данный момент в rax лежит больший корень


