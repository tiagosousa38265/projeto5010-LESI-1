#include <stdio.h>

#include "registos.h"
#include "utils/Array.h"
#include "dados.h"

int main(int argc, char** argv)
{
    Array Leitores;
    array_init(&Leitores, sizeof(Leitor));

    if (!CarregarLeitores(&Leitores))
        printf("Erro ao carregar leitores!\n");

    for (size_t i = 0; i <= Leitores.tamanho; i++)
    {
        Leitor* leitor = (Leitor*)array_at(&Leitores, i);
        printf("%d;%s;%s\n", leitor->ID, leitor->nome, leitor->email);
    }

    return 0;
}