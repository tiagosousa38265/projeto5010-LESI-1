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

bool SalvarLeitor(const Leitor* leitor)
{
    FILE* fptr;
    fptr = fopen("data/leitores.txt", "a");
    if (fptr == NULL)
        return false;

    if (fprintf(fptr, "%d;%s;%s\n", leitor->ID, leitor->nome, leitor->email) < 0)
    {
        fclose(fptr);
        return false;
    }

    if (fclose(fptr) == EOF)
        return false;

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

bool SalvarEmprestimo(const Emprestimo* emprestimo)
{
    FILE* fptr;
    fptr = fopen("data/emprestimos.txt", "a");
    if (fptr == NULL)
        return false;

    if (fprintf(fptr, "%d;%d;%d;%d;%s\n", emprestimo->ID_Leitor, emprestimo->ano, emprestimo->mes, emprestimo->dia, emprestimo->ISBN) < 0)
    {
        fclose(fptr);
        return false;
    }

    if (fclose(fptr) == EOF)
        return false;

    return true;
}

int CarregarLivros(Livro Livros[500])
{
    FILE* fptr;
    fptr = fopen("data/livros.txt", "r");
    if (fptr == NULL)
        return -1;

    char linha[512];
    int i = 0;
    while(fgets(linha, sizeof(linha), fptr))
    {
        if (sscanf(linha, "%13[^;];%149[^;];%99[^;];%99[^;];%d\n", Livros[i].ISBN, Livros[i].titulo, Livros[i].autor, Livros[i].editora, &Livros[i].ano) != 5)
            continue;

        i++;
    }

    fclose(fptr);
    return i;
}