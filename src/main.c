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
#include "renovacao.h"

int main(int argc, char** argv)
{
    setvbuf(stdout, NULL, _IOFBF, 1 << 16);
    setlocale(LC_ALL, "PT_PT.UTF-8");
    const char* opcoes[] = {"Criar empréstimo", "Consultar leitores", "Consultar empréstimos", "Consultar multas", "Renovar empréstimo"};
    int quantidade = 5;

    Array emprestimos;
    array_init(&emprestimos, sizeof(Emprestimo));

    if (!CarregarEmprestimos(&emprestimos))
    {
        printf("Erro ao carregar empréstimos!\n");
        return 1; // sem isto, guardar apagaria o ficheiro
    }

    while (true)
    {
        int opcao = SelecionarOpcao(opcoes, quantidade, false);
        switch (opcao)
        {
        case 0:
            CriarEmprestimo(&emprestimos);
            break;
        case 4:
            RenovarEmprestimo(&emprestimos);
            break;
        }
    }

    return 0;
}
/*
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
    
    int id, dia, mes, ano;
    //Obtém o tempo atual em segundos desde 1 de janeiro de 1970
    time_t segundos;
    time(&segundos);

    //Converte para a hora e data local do computador
    struct tm *data_atual = localtime(&segundos);

    //Extrai os valores
    dia = data_atual->tm_mday;         //Dia do mês (1 a 31)
    mes = data_atual->tm_mon + 1;      //Mês (0 a 11)
    ano = data_atual->tm_year + 1900;  //Anos desde 1900
    Array emprestimos_vencidos = emprestimov(&Emprestimos, dia, mes, ano);

    for (size_t i = 0; i < emprestimos_vencidos.tamanho; i++)
    {
        Emprestimo* pEmprestimo = (Emprestimo*)(array_at(&emprestimos_vencidos, i));
        printf("O emprestimo com ISBN %s está vencido\n", pEmprestimo->ISBN);
    }
    
    Livro livros[500];
    int tamanho = CarregarLivros(livros);
    if (tamanho == -1)
        printf("Erro ao carregar livros!\n");


    array_destroy(&Leitores);
    array_destroy(&Emprestimos);
    return 0;
}
*/