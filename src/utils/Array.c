#include <stddef.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>
#include "Array.h"

void array_init(Array* array, size_t tamanhoElemento)
{
    array->dados = NULL;
    array->tamanho = 0;
    array->capacidade = 0;
    array->tamanhoElemento = tamanhoElemento;
}

int array_push_back(Array* array, const void* elemento)
{
    if (array->tamanho == array->capacidade)
    {
        size_t nova_capacidade = array->capacidade == 0 ? 2 : array->capacidade * 2;

        void* temp = realloc(array->dados, nova_capacidade * array->tamanhoElemento);
        if (temp == NULL)
            return 0;

        array->dados = temp;
        array->capacidade = nova_capacidade;
    }

    void* destino = (char*)array->dados + array->tamanho * array->tamanhoElemento;
    memcpy(destino, elemento, array->tamanhoElemento);
    
    array->tamanho++;
    return 1;
}

void* array_at(Array* array, size_t indice)
{
    if (indice >= array->tamanho)
        return NULL;

    return (char*)array->dados + indice * array->tamanhoElemento;
}

int array_remove(Array* array, size_t indice)
{
    if (indice >= array->tamanho)
        return 0;

    if (indice < array->tamanho - 1)
    {
        void* destino = (char*)array->dados + indice * array->tamanhoElemento;
        void* origem = (char*)destino + array->tamanhoElemento;

        size_t bytes = (array->tamanho - indice - 1) * array->tamanhoElemento;

        memmove(destino, origem, bytes);
    }

    array->tamanho--;
    return 1;
}

void array_destroy(Array* array)
{
    free(array->dados);

    array->dados = NULL;
    array->tamanho = 0;
    array->capacidade = 0;
    array->tamanhoElemento = 0;
}
