#ifndef ARRAY_H
#define ARRAY_H

#include <stddef.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>

typedef struct
{
    void* dados;
    size_t tamanho;
    size_t capacidade;
    size_t tamanhoElemento;
} Array;

void array_init(Array* array, size_t tamanhoElemento);
int array_push_back(Array* array, const void* elemento);
void* array_at(Array* array, size_t indice);
int array_remove(Array* array, size_t indice);
void array_destroy(Array* array);

#endif