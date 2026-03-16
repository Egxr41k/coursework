// func_pro:
char * str_cpy(char * rsi, char * rdi){
    // mov rax, rdi
    char * rax = rdi;
    // .L2:
    for (;;) {
    //     mov dl, [rsi]
    char dl = *rsi;
    //     mov [rdi], dl
    *rdi = dl;
    //     test dl, dl
    //     jz .L3
        if (dl == 0) return rax;
    //     inc rsi
    rsi++;
    //     inc rdi
    rdi++;
    //     jmp .L2
    }
    //.L3:
    //  ret
}


// func_final:
void str_reverse (char * rdi) {
//     mov rsi, rdi
    char* rsi = rdi;
// .L1:
    for (;;) {
//     mov al, [rdi]
        char al = *rdi;
//     test al, al
//     jz .L2
        if (al == 0){
            rdi--;
            break;
        }
//     inc rdi
        rdi++;
//     jmp .L1
    }
//
// .L2:
//     dec rdi
// .L3:
    for (;;) {
//     cmp rsi, rdi
//     jae .L4
        if (rsi >= rdi) return;
//     mov al, [rsi]
        char al = *rsi;
//     mov dl, [rdi]
        char dl = *rdi;
//     mov [rsi], dl
        *rsi = dl;
//     mov [rdi], al
        *rdi = al;
//     inc rsi
        rsi++;
//     dec rdi
        rdi--;
//     jmp .L3
    }
// .L4:
//     ret
}
