#include <stdio.h>
#include "dados.h"

bool CarregarLeitores(Array* Leitores)
{
    FILE* fptr;
    fptr = fopen("data/leitores.txt", "r");
    if (fptr == NULL)
        return false;

    char linha[256];
    while (fgets(linha, sizeof(linha), fptr) != NULL)
    {
        Leitor leitor;

        if (sscanf(linha, "%d;%99[^;];%99[^\r\n]", &leitor.ID, leitor.nome, leitor.email) != 3)
            continue;

        if (!array_push_back(Leitores, &leitor))
        {
            fclose(fptr);
            return false;
        }
    }

    fclose(fptr);
    return true;
}

bool CarregarEmprestimos(Array* Emprestimos)
{
    FILE* fptr;
    fptr = fopen("data/emprestimos.txt", "r");
    if (fptr == NULL)
        return false;

    char linha[256];
    while (fgets(linha, sizeof(linha), fptr) != NULL)
    {
        Emprestimo emprestimo;
        if (sscanf(linha, "%d;%d;%d;%d;%s\n", &emprestimo.ID_Leitor, &emprestimo.ano, &emprestimo.mes, &emprestimo.dia, &emprestimo.ISBN) != 5)
            continue;

        if (!array_push_back(Emprestimos, &emprestimo))
        {
            fclose(fptr);
            return false;
        }
    }

    fclose(fptr);
    return true;
}