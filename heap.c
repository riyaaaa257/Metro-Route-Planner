/* Binary min-heap in C: the priority queue for Dijkstra */
#include "heap.h"
static void swap(Item *x, Item *y) { Item t = *x; *x = *y; *y = t; }
void heap_push(Heap *h, int cost, int node) {
    if (h->n >= 4096) return;
    int i = h->n++;
    h->a[i].cost = cost; h->a[i].node = node;
    while (i && h->a[(i-1)/2].cost > h->a[i].cost) { swap(&h->a[i], &h->a[(i-1)/2]); i = (i-1)/2; }
}
Item heap_pop(Heap *h) {
    Item top = h->a[0];
    h->a[0] = h->a[--h->n];
    for (int i = 0;;) {
        int l = 2*i+1, r = l+1, m = i;
        if (l < h->n && h->a[l].cost < h->a[m].cost) m = l;
        if (r < h->n && h->a[r].cost < h->a[m].cost) m = r;
        if (m == i) break;
        swap(&h->a[i], &h->a[m]); i = m;
    }
    return top;
}
