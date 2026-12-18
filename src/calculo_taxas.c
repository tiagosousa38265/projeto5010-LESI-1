#ifndef CALCULO_TAXAS_H
#define CALCULO_TAXAS_H

#include <time.h>
#include <stdio.h>
#include <stdbool.h>

#include "utils/Array.h"
#include "calculo_taxas.h"
#include "dados.h"

/*

int main()
{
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
    
    printf("Data atual: %02d/%02d/%d\n", dia, mes, ano);

    return 0;
}
*/
Array emprestimov(Array* array, int dia, int mes, int ano)
{
    Array emprestimos_vencidos;
    array_init(&emprestimos_vencidos, sizeof(Emprestimo));
    for (size_t i = 0; i < array->tamanho; i++)
    {
        Emprestimo* pEmprestimo = (Emprestimo*)(array_at(array, i));
        if(pEmprestimo->anofinal < ano)
        {
            array_push_back(&emprestimos_vencidos,pEmprestimo);
        }
        else if(pEmprestimo->mesfinal < mes)
        {
            array_push_back(&emprestimos_vencidos,pEmprestimo);
        }
        else if(pEmprestimo->diafinal < dia)
        {
            array_push_back(&emprestimos_vencidos,pEmprestimo);
        }
    }
    return emprestimos_vencidos;
}
int calculataxa(int id, int dia, int mes, int ano)
{
    
}
#endif