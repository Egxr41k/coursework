
int strlen (char * rdi) {
    int rax = 0;
    if (rdi == 0) return rax;

   for(;;){
       if (rdi[rax]== 0) return rax;
       rax++;
       rdi++;
   }
}
