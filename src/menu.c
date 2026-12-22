#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <stdbool.h>

#include "utils/Array.h"
#include "registos.h"
#include "menu.h"

void CriarEmprestimo(Array emprestimos)
{
    printf("==== NOVO EMPRÉSTIMO ====\n");
    while (true)
    {
        printf("ID do leitor: ");
        int id_leitor;
        scanf("%d", &id_leitor);

        if (id_leitor < 0)
        {
            printf("IDs negativos não são permitidos! Tente novamente.\n");
            continue;
        }
    }
    return true;
}