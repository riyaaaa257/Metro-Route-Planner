#ifndef HEAP_H
#define HEAP_H
#ifdef __cplusplus
extern "C" {
#endif
typedef struct { int cost, node; } Item;
typedef struct { Item a[4096]; int n; } Heap;
void heap_push(Heap *h, int cost, int node);
Item heap_pop(Heap *h);
#ifdef __cplusplus
}
#endif
#endif
