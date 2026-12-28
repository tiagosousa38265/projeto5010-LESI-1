#include <stdio.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#include "dados.h"
#include "menu.h"
#include "renovacao.h"

#define DIAS_EMPRESTIMO 7
#define FICHEIRO_EMPRESTIMOS "data/emprestimos.txt"

// Devolve o empréstimo deste livro, ou NULL se o livro estiver disponível
Emprestimo* ProcurarEmprestimo(Array* emprestimos, const char* isbn)
{
    for (size_t i = 0; i < emprestimos->tamanho; i++)
    {
        Emprestimo* e = (Emprestimo*)array_at(emprestimos, i);
        if (strcmp(e->ISBN, isbn) == 0)
            return e;
    }
    return NULL;
}

// Reescreve o ficheiro com todos os empréstimos
bool GuardarEmprestimos(Array* emprestimos)
{
    FILE* f = fopen(FICHEIRO_EMPRESTIMOS, "w");
    if (f == NULL)
        return false;

    for (size_t i = 0; i < emprestimos->tamanho; i++)
    {
        Emprestimo* e = (Emprestimo*)array_at(emprestimos, i);
        fprintf(f, "%d;%d;%d;%d;%s\n", e->ID_Leitor, e->ano, e->mes, e->dia, e->ISBN);
    }

    return fclose(f) == 0;
}

// Soma dias a uma data (o mktime acerta a mudança de mês e de ano)
static struct tm SomarDias(int ano, int mes, int dia, int dias)
{
    struct tm data = {0};

    data.tm_year = ano - 1900;
    data.tm_mon = mes - 1;
    data.tm_mday = dia + dias;
    data.tm_hour = 12;
    data.tm_isdst = -1;
    mktime(&data);
    return data;
}

static bool EmAtraso(const Emprestimo* e)
{
    struct tm fim = SomarDias(e->ano, e->mes, e->dia, DIAS_EMPRESTIMO);
    time_t agora = time(NULL);
    struct tm* t = localtime(&agora);
    struct tm hoje = SomarDias(t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, 0);

    return mktime(&hoje) > mktime(&fim);
}

void RenovarEmprestimo(Array* emprestimos)
{
    printf("==== RENOVAR EMPRÉSTIMO ====\n");
    int id = LerIdLeitor();

    Livro livros[MAX_OPCOES];
    int tamanho = CarregarLivros(livros);

    // Junta os empréstimos deste leitor para ele escolher um
    Emprestimo* doLeitor[MAX_OPCOES];
    const char* opcoes[MAX_OPCOES];
    int quantidade = 0;

    for (size_t i = 0; i < emprestimos->tamanho && quantidade < MAX_OPCOES; i++)
    {
        Emprestimo* e = (Emprestimo*)array_at(emprestimos, i);
        if (e->ID_Leitor != id)
            continue;

        doLeitor[quantidade] = e;
        opcoes[quantidade] = e->ISBN; // mostra o título, se o livro estiver no catálogo
        for (int j = 0; j < tamanho; j++)
        {
            if (strcmp(livros[j].ISBN, e->ISBN) == 0)
                opcoes[quantidade] = livros[j].titulo;
        }
        quantidade++;
    }

    if (quantidade == 0)
    {
        printf("Este leitor não tem livros requisitados.\n");
        EsperarEnter();
        return;
    }

    int escolha = SelecionarOpcao(opcoes, quantidade, true);
    if (escolha == -1)
        return;

    Emprestimo* e = doLeitor[escolha];
    if (EmAtraso(e))
    {
        printf("\n\033[31mO empréstimo está em atraso, não pode ser renovado.\033[m\n");
        EsperarEnter();
        return;
    }

    // O novo período de 7 dias começa quando o atual acaba
    struct tm inicio = SomarDias(e->ano, e->mes, e->dia, DIAS_EMPRESTIMO);
    e->ano = inicio.tm_year + 1900;
    e->mes = inicio.tm_mon + 1;
    e->dia = inicio.tm_mday;

    if (!GuardarEmprestimos(emprestimos))
        printf("\n\033[31mErro ao guardar a renovação.\033[m\n");
    else
    {
        struct tm fim = SomarDias(e->ano, e->mes, e->dia, DIAS_EMPRESTIMO);
        printf("\n\033[32mRenovado. Entregar até %02d/%02d/%04d.\033[m\n", fim.tm_mday, fim.tm_mon + 1, fim.tm_year + 1900);
    }
    EsperarEnter();
}
