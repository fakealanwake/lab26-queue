#ifndef _UDT_H_
#define _UDT_H_

#include <stdbool.h>
#include <stddef.h>

typedef int   key_type;
typedef float value_type;

typedef struct {
    key_type   key;
    value_type value;
} data_type;

#define MAX_SIZE 256

/* очередь на кольцевом массиве */
typedef struct {
    data_type items[MAX_SIZE];
    int front; /* индекс первого элемента */
    int back;  /* индекс за последним элементом */
    int count;
} udt;

void      udt_create(udt *q);
bool      udt_is_empty(const udt *q);
void      udt_push_front(udt *q);
void      udt_push_back(udt *q, data_type d);
data_type udt_pop_front(udt *q);
void      udt_pop_back(udt *q);
void      udt_print(const udt *q);
size_t    udt_size(const udt *q);
void      udt_insert(udt *q, const data_type d); /* вставка с сохранением порядка */
void      udt_erase(udt *q, const key_type k);

#endif
