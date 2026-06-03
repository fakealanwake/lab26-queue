#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* сортировка очереди методом простой вставки */
static void sort_by_insertion(udt *q) {
    udt sorted;
    udt_create(&sorted);

    /* берём по одному элементу и вставляем в нужное место */
    while (!udt_is_empty(q)) {
        data_type d = udt_pop_front(q);
        udt_insert(&sorted, d);
    }

    /* возвращаем результат в исходную очередь */
    while (!udt_is_empty(&sorted)) {
        udt_push_back(q, udt_pop_front(&sorted));
    }
}

int main(void) {
    srand((unsigned)time(NULL));

    udt q;
    udt_create(&q);

    int n = 8;
    printf("Заполняем очередь %d случайными элементами:\n", n);
    for (int i = 0; i < n; i++) {
        data_type d;
        d.key   = rand() % 100;
        d.value = (float)(rand() % 1000) / 10.0f;
        udt_push_back(&q, d);
    }
    udt_print(&q);

    printf("\nСортировка простой вставкой:\n");
    sort_by_insertion(&q);
    udt_print(&q);

    printf("\nВставка элемента [50:3.14] в упорядоченную очередь:\n");
    data_type ins = {50, 3.14f};
    udt_insert(&q, ins);
    udt_print(&q);

    printf("\nУдаление элемента с ключом 50:\n");
    udt_erase(&q, 50);
    udt_print(&q);

    return 0;
}
