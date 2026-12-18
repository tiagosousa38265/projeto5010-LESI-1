#ifndef CALCULO_TAXAS_H
#define CALCULO_TAXAS_H

#include <time.h>
#include <stdio.h>
#include <stdbool.h>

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

    if(emprestimov(dia, mes, ano)!=0)
    {
        printf("O empréstimo esta vencido");
        calculataxa(id, dia, mes, ano);
    }
    return 0;
}
int emprestimov(int dia, int mes, int ano)
{
    int id, diafinal, mesfinal, anofinal;
    if(anofinal < ano)
    {
        return id;
    }
    else if(mesfinal < mes)
    {
        return id;
    }
    else if(diafinal < dia)
    {
        return id;
    }
    else
    {
        return 0;
    }
}
int calculataxa(int id, int dia, int mes, int ano)
{
    
}
#endif