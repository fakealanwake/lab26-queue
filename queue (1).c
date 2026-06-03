#include "queue.h"
#include <stdio.h>
#include <stdlib.h>

void udt_create(udt *q) {
    q->front = 0;
    q->back  = 0;
    q->count = 0;
}

bool udt_is_empty(const udt *q) {
    return q->count == 0;
}

size_t udt_size(const udt *q) {
    return (size_t)q->count;
}

/* добавить элемент в конец */
void udt_push_back(udt *q, data_type d) {
    if (q->count >= MAX_SIZE) {
        fprintf(stderr, "Очередь переполнена\n");
        exit(EXIT_FAILURE);
    }
    q->items[q->back] = d;
    q->back = (q->back + 1) % MAX_SIZE;
    q->count++;
}

/* извлечь элемент из начала */
data_type udt_pop_front(udt *q) {
    if (udt_is_empty(q)) {
        fprintf(stderr, "Очередь пуста\n");
        exit(EXIT_FAILURE);
    }
    data_type d = q->items[q->front];
    q->front = (q->front + 1) % MAX_SIZE;
    q->count--;
    return d;
}

void udt_push_front(udt *q) {
    (void)q; /* не используется для очереди */
}

/* удалить последний элемент */
void udt_pop_back(udt *q) {
    if (udt_is_empty(q)) {
        fprintf(stderr, "Очередь пуста\n");
        exit(EXIT_FAILURE);
    }
    q->back = (q->back - 1 + MAX_SIZE) % MAX_SIZE;
    q->count--;
}

/* посмотреть первый элемент без удаления */
static data_type udt_peek_front(const udt *q) {
    return q->items[q->front];
}

/* вставка элемента с сохранением порядка возрастания по ключу */
void udt_insert(udt *q, const data_type d) {
    udt tmp;
    udt_create(&tmp);

    /* переносим в tmp всё, что меньше или равно d */
    while (!udt_is_empty(q) && udt_peek_front(q).key <= d.key) {
        udt_push_back(&tmp, udt_pop_front(q));
    }

    /* оставшиеся (больше d) сохраняем отдельно */
    udt tail;
    udt_create(&tail);
    while (!udt_is_empty(q)) {
        udt_push_back(&tail, udt_pop_front(q));
    }

    /* собираем: меньшие + d + большие */
    while (!udt_is_empty(&tmp)) {
        udt_push_back(q, udt_pop_front(&tmp));
    }
    udt_push_back(q, d);
    while (!udt_is_empty(&tail)) {
        udt_push_back(q, udt_pop_front(&tail));
    }
}

/* удалить первый элемент с заданным ключом */
void udt_erase(udt *q, const key_type k) {
    udt tmp;
    udt_create(&tmp);
    bool removed = false;

    while (!udt_is_empty(q)) {
        data_type d = udt_pop_front(q);
        if (!removed && d.key == k) {
            removed = true; /* пропускаем нужный элемент */
        } else {
            udt_push_back(&tmp, d);
        }
    }

    while (!udt_is_empty(&tmp)) {
        udt_push_back(q, udt_pop_front(&tmp));
    }
}

void udt_print(const udt *q) {
    printf("Очередь (начало -> конец): ");
    if (udt_is_empty(q)) {
        printf("<пусто>");
    } else {
        for (int i = 0; i < q->count; i++) {
            int idx = (q->front + i) % MAX_SIZE;
            printf("[%d:%.2f] ", q->items[idx].key, q->items[idx].value);
        }
    }
    printf("\n");
}
