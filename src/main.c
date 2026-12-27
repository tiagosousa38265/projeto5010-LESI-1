#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <locale.h>

#include "registos.h"
#include "utils/Array.h"
#include "dados.h"
#include "calculo_taxas.h"
#include "menu.h"

int main(int argc, char** argv)
{
    setvbuf(stdout, NULL, _IOFBF, 1 << 16);
    setlocale(LC_ALL, "PT_PT.UTF-8");
    const char* opcoes[] = {"Criar empréstimo", "Registar leitor" , "Consultar leitores", "Consultar empréstimos", "Consultar multas", "Sair"};
    int quantidade = 6;

    Array emprestimos;
    array_init(&emprestimos, sizeof(Emprestimo));
    if (!CarregarEmprestimos(&emprestimos))
    {
        printf("Erro ao carregar empréstimos!\n");
        return 1;
    }

    Array leitores;
    array_init(&leitores, sizeof(Leitor));
    if (!CarregarLeitores(&leitores))
    {
        printf("Erro ao carregar leitores!\n");
        return 1;
    }

    while (true)
    {
        int opcao = SelecionarOpcao(opcoes, quantidade, false);
        switch (opcao)
        {
        case 0:
            CriarEmprestimo(&emprestimos, &leitores);
            break;
        case 1:
            RegistarLeitor(&leitores);
            break;
        case 5:
            return 0;
        default:
            break;
        }
    }

    return 0;
}
