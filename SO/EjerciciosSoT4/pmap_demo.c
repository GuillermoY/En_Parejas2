#include "my_malloc.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
int main(int argc,char **argv) {
    unsigned pausa=argc>1?(unsigned)atoi(argv[1]):30;
    size_t size=900*1024;
    void *p=my_malloc(size);
    if(!p) return 1;
    printf("PID: %ld, direccion: %p\n",(long)getpid(),p);
    puts("Antes de escribir"); fflush(stdout); sleep(pausa);
    memset(p,0,size);
    puts("Despues de escribir"); fflush(stdout); sleep(pausa);
    my_free(p); return 0;
}
