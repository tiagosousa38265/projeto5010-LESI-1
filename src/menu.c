#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>

#include "utils/Array.h"
#include "registos.h"
#include "menu.h"

bool LerInteiro(int* valor)
{
    char buffer[100];
    char* fim;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
        return false;

    errno = 0;
    long numero = strtol(buffer, &fim, 10);

    if (fim == buffer)
        return false;

    while(isspace((unsigned char)*fim))
        fim++;

    if (*fim != '\0' || errno == ERANGE || numero < INT_MIN || numero > INT_MAX)
        return false;

    *valor = (int)numero;
    return true;
}

int SelecionarOpcao(const char* opcoes[], int quantidade)
{
    int selecionado = 0;
    while (true)
    {
        system("cls");
        for (int i = 0; i < quantidade; i++)
        {
            if (selecionado == i)
                printf("\033[36m> %d. %s\033[m\n", i + 1, opcoes[i]);
            else
                printf("%d. %s\n", i + 1, opcoes[i]);
        }

        int key = _getch();
        if (key == 0 || key == 224)
        {
            key = _getch();
            if (key == 72 && selecionado > 0)
                selecionado--;

            if (key == 80 && selecionado < quantidade - 1)
                selecionado++;
        }
        else if (key == 13)
        {
            break;
        }
    }
    return selecionado;
}

void CriarEmprestimo(Array emprestimos)
{
    printf("==== NOVO EMPRÉSTIMO ====\n");
    while (true)
    {
        printf("ID do leitor: ");
        int id_leitor;
        scanf("%d", &id_leitor);

        if (!LerInteiro(&id_leitor))
        {
            printf("Insira um valor válido.\n");
            continue;
        }

        if (id_leitor < 0)
        {
            printf("IDs negativos não são permitidos! Tente novamente.\n");
            continue;
        }

        Emprestimo emprestimo;
    }
}