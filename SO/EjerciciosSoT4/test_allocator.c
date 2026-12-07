#include "my_malloc.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    setbuf(stdout,NULL);
    puts("Reservar A=256, B=128, C=512, D=128");
    void *a=my_malloc(256), *b=my_malloc(128), *c=my_malloc(512), *d=my_malloc(128);
    assert(a&&b&&c&&d);
    puts("Liberar A y C"); my_free(a); my_free(c);
    puts("Reservar 160: debe elegir A y dividirlo");
    void *e=my_malloc(160); assert(e==a);
    puts("Reservar 500: debe elegir C sin dividirlo");
    void *f=my_malloc(500); assert(f==c);
    puts("Liberar E, F y B: fusion con ambos vecinos");
    my_free(e); my_free(f); my_free(b);
    puts("Liberar D: recuperar toda la region"); my_free(d);
    assert(my_malloc(0)==NULL); assert(my_malloc(2*1024*1024)==NULL);
    my_free(d); int local; my_free(&local);
    puts("Pruebas correctas"); return 0;
}
