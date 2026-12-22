#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <locale.h>

#include "registos.h"
#include "utils/Array.h"
#include "dados.h"

int main(int argc, char** argv)
{
    setlocale(LC_ALL, "PT_PT.UTF-8");

    Array Leitores;
    array_init(&Leitores, sizeof(Leitor));

    Array Emprestimos;
    array_init(&Emprestimos, sizeof(Emprestimo));

    if (!CarregarLeitores(&Leitores))
        printf("Erro ao carregar leitores!\n");

    if (!CarregarEmprestimos(&Emprestimos))
        printf("Erro ao carregar empréstimos!\n");

    for (size_t i = 0; i < Leitores.tamanho; i++)
    {
        Leitor* pleitor = (Leitor*)array_at(&Leitores, i);
        printf("%d;%s;%s\n", pleitor->ID, pleitor->nome, pleitor->email);
    }

    for (size_t i = 0; i < Emprestimos.tamanho; i++)
    {
        Emprestimo* pemprestimo = (Emprestimo*)array_at(&Emprestimos, i);
        printf("%d;%d;%d;%d;%s\n", pemprestimo->ID_Leitor, pemprestimo->ano, pemprestimo->mes, pemprestimo->dia, pemprestimo->ISBN);
    }

    Livro livros[500];
    int tamanho = CarregarLivros(livros);
    if (tamanho == -1)
        printf("Erro ao carregar livros!\n");

    array_destroy(&Leitores);
    array_destroy(&Emprestimos);
    return 0;
}