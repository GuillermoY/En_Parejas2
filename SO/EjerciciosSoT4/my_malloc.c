#define _DEFAULT_SOURCE
#include "my_malloc.h"
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define REGION (1024UL * 1024)
#define ALIGN _Alignof(max_align_t)
typedef union Block Block;
union Block {
    struct { size_t size; int libre; Block *prev, *next; } b;
    max_align_t alignment;
};
static Block *head;
static void debug(void) {
    const char *d = getenv("MY_MALLOC_DEBUG");
    if (!d || strcmp(d,"1")) return;
    fprintf(stderr,"Huecos libres:\n");
    int n=0;
    for (Block *p=head;p;p=p->b.next) if(p->b.libre) {
        fprintf(stderr,"  offset=%zu size=%zu\n",(size_t)((char *)(p+1)-(char *)head),p->b.size); n++;
    }
    if(!n) fprintf(stderr,"  Ninguno\n");
}
void *my_malloc(size_t size) {
    if (!size || size > SIZE_MAX-(ALIGN-1)) { debug(); return NULL; }
    size = (size+ALIGN-1)/ALIGN*ALIGN;
    if (!head) {
        void *r=mmap(NULL,REGION,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
        if(r==MAP_FAILED) { debug(); return NULL; }
        head=r; head->b.size=REGION-sizeof(Block); head->b.libre=1;
        head->b.prev=head->b.next=NULL;
    }
    Block *best=NULL;
    for(Block *p=head;p;p=p->b.next)
        if(p->b.libre && p->b.size>=size && (!best || p->b.size<best->b.size)) best=p;
    if(!best) { debug(); return NULL; }
    // Dividir solo si cabe una cabecera y un bloque alineado.
    if(best->b.size-size>=sizeof(Block)+ALIGN) {
        Block *r=(Block *)((char *)(best+1)+size);
        r->b.size=best->b.size-size-sizeof(Block); r->b.libre=1;
        r->b.prev=best; r->b.next=best->b.next;
        if(r->b.next) r->b.next->b.prev=r;
        best->b.next=r; best->b.size=size;
    }
    best->b.libre=0; debug(); return best+1;
}
static void fusionar(Block *p) {
    Block *n=p->b.next;
    p->b.size+=sizeof(Block)+n->b.size;
    p->b.next=n->b.next;
    if(p->b.next) p->b.next->b.prev=p;
}
void my_free(void *ptr) {
    Block *p=head;
    while(p && (void *)(p+1)!=ptr) p=p->b.next;
    if(!p || p->b.libre) { debug(); return; }
    p->b.libre=1;
    if(p->b.next && p->b.next->b.libre) fusionar(p);
    if(p->b.prev && p->b.prev->b.libre) fusionar(p->b.prev);
    debug();
}
