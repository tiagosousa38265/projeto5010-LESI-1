#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "utils/Array.h"
#include "utils/input.h"
#include "registos.h"
#include "dados.h"
#include "menu.h"

#define ITEMS_VISIVEIS 20
#define MAX_OPCOES 500

void LimparLinha(int linha)
{
    printf("\033[%d;1H\033[2K", linha);
}

void PosicionarCursor(int linha, int coluna)
{
    printf("\033[%d;%dH", linha, coluna);
}

void MostrarCursor(bool mostrar)
{
    mostrar ? printf("\033[?25h") : printf("\033[?25l");
}

// Linha atual do cursor na janela visível (começa em 1, como no ANSI)
int LinhaAtual()
{
    CONSOLE_SCREEN_BUFFER_INFO info;

    fflush(stdout);
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

    return info.dwCursorPosition.Y - info.srWindow.Top + 1;
}

// Reserva linhas (faz scroll se for preciso) e devolve a primeira
static int ReservarLinhas(int quantidade)
{
    for (int i = 0; i < quantidade; i++)
        printf("\n");
    printf("\033[%dA", quantidade);

    return LinhaAtual();
}

static void EsperarEnter(void)
{
    printf("Prima [ENTER] para continuar.");

    KEY_EVENT_RECORD tecla;
    while (LerTecla(&tecla) && tecla.wVirtualKeyCode != VK_RETURN)
        continue;
}

static void DesenharItem(const char* texto, bool selecionado)
{
    if (selecionado)
        printf("\033[36m> %s\033[m\033[K\n", texto);
    else
        printf("  %s\033[K\n", texto);
}

// Trata as setas e mantém a seleção dentro da parte visível
static void Navegar(WORD tecla, int quantidade, int* selecionado, int* scroll)
{
    if (tecla == VK_UP && *selecionado > 0)
        (*selecionado)--;

    if (tecla == VK_DOWN && *selecionado < quantidade - 1)
        (*selecionado)++;

    if (*selecionado < *scroll)
        *scroll = *selecionado;

    if (*selecionado >= *scroll + ITEMS_VISIVEIS)
        *scroll = *selecionado - ITEMS_VISIVEIS + 1;
}

int SelecionarOpcao(const char* opcoes[], int quantidade, bool emMenu)
{
    if (quantidade <= 0)
        return -1;

    int selecionado = 0;
    int scroll = 0;
    int resultado = -1;
    int visiveis = quantidade < ITEMS_VISIVEIS ? quantidade : ITEMS_VISIVEIS;

    if (!emMenu)
    {
        fflush(stdout);
        system("cls");
    }

    int linhaInicial = ReservarLinhas(visiveis);
    MostrarCursor(false);

    KEY_EVENT_RECORD tecla;
    
    while (true)
    {
        PosicionarCursor(linhaInicial, 1);

        for (int i = scroll; i < scroll + visiveis; i++)
        {
            char texto[512];
            snprintf(texto, sizeof(texto), "%d. %s", i + 1, opcoes[i]);
            DesenharItem(texto, i == selecionado);
        }

        if (!LerTecla(&tecla) || tecla.wVirtualKeyCode == VK_ESCAPE)
            break;

        if (tecla.wVirtualKeyCode == VK_RETURN)
        {
            resultado = selecionado;
            break;
        }

        Navegar(tecla.wVirtualKeyCode, quantidade, &selecionado, &scroll);
    }

    MostrarCursor(true);
    return resultado;
}

static int Filtrar(const char* opcoes[], int quantidade, const wchar_t* pesquisa, int resultados[])
{
    int total = 0;

    if (pesquisa[0] == L'\0')
        return 0;

    for (int i = 0; i < quantidade; i++)
    {
        if (ContemTexto(opcoes[i], pesquisa))
            resultados[total++] = i;
    }

    return total;
}

static void DesenharPesquisa(const char* opcoes[], const wchar_t* pesquisa, const int resultados[], int total, int selecionado, int scroll)
{
    char texto[512] = "";
    WideCharToMultiByte(CP_UTF8, 0, pesquisa, -1, texto, sizeof(texto), NULL, NULL);

    printf("========== PESQUISA ==========\033[K\n\033[K\n");
    printf("Pesquisa: %s_\033[K\n\033[K\n", texto);

    if (pesquisa[0] == L'\0')
        printf("Comece a escrever para pesquisar...\033[K\n");
    else if (total == 0)
        printf("Nenhum resultado encontrado.\033[K\n");
    else
    {
        printf("%d resultados encontrados:\033[K\n\033[K\n", total);

        for (int i = scroll; i < total && i < scroll + ITEMS_VISIVEIS; i++)
            DesenharItem(opcoes[resultados[i]], i == selecionado);
    }

    printf("\033[K\n[UP/DOWN] Navegar | [ENTER] Selecionar");
    printf(" | [BACKSPACE] Apagar | [ESC] Sair");
    printf("\033[J"); // apaga restos do ecrã anterior
}

int Pesquisar(const char* opcoes[], int quantidade)
{
    if (quantidade < 0 || quantidade > MAX_OPCOES)
        return -1;

    wchar_t pesquisa[150] = L"";
    int pos = 0;
    int resultados[MAX_OPCOES];
    int selecionado = 0;
    int scroll = 0;
    int resultado = -1;

    int linhaInicial = ReservarLinhas(ITEMS_VISIVEIS + 8);
    MostrarCursor(false);

    KEY_EVENT_RECORD tecla;

    while (true)
    {
        int total = Filtrar(opcoes, quantidade, pesquisa, resultados);

        PosicionarCursor(linhaInicial, 1);
        DesenharPesquisa(opcoes, pesquisa, resultados, total, selecionado, scroll);

        if (!LerTecla(&tecla) || tecla.wVirtualKeyCode == VK_ESCAPE)
            break;

        if (tecla.wVirtualKeyCode == VK_RETURN && total > 0)
        {
            resultado = resultados[selecionado];
            break;
        }

        wchar_t letra = tecla.uChar.UnicodeChar;
        bool mudou = false;

        if (tecla.wVirtualKeyCode == VK_BACK && pos > 0)
        {
            pesquisa[--pos] = L'\0';
            mudou = true;
        }
        else if (letra >= L' ' && pos < 149)
        {
            pesquisa[pos++] = letra;
            pesquisa[pos] = L'\0';
            mudou = true;
        }

        if (mudou)
            selecionado = scroll = 0;
        else
            Navegar(tecla.wVirtualKeyCode, total, &selecionado, &scroll);
    }

    MostrarCursor(true);
    return resultado;
}

const char* SelecionarLivro(Livro livros[], int tamanho)
{
    const char* titulos[MAX_OPCOES];

    for (int i = 0; i < tamanho; i++)
        titulos[i] = livros[i].titulo;

    int indice = Pesquisar(titulos, tamanho);

    if (indice == -1)
        return NULL;

    return livros[indice].ISBN;
}

static int LerIdLeitor(void)
{
    int id;

    while (true)
    {
        printf("ID do leitor: ");

        if (!LerInteiro(&id))
            printf("\033[31mInsira um valor válido.\033[m\n");
        else if (id < 0)
            printf("\033[31mIDs negativos não são permitidos! Tente novamente.\033[m\n");
        else
            return id;
    }
}

static void DefinirDataAtual(Emprestimo* emprestimo)
{
    time_t agora = time(NULL);
    struct tm* t = localtime(&agora);

    emprestimo->ano = t->tm_year + 1900;
    emprestimo->mes = t->tm_mon + 1;
    emprestimo->dia = t->tm_mday;
}

#define DIAS_EMPRESTIMO 7
#define FICHEIRO_EMPRESTIMOS "data/emprestimos.txt"

// Devolve o empréstimo deste livro, ou NULL se o livro estiver disponível
static Emprestimo* ProcurarEmprestimo(Array* emprestimos, const char* isbn)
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
static bool GuardarEmprestimos(Array* emprestimos)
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

void CriarEmprestimo(Array* emprestimos)
{
    printf("==== NOVO EMPRÉSTIMO ====\n");

    Emprestimo emprestimo = {0};
    emprestimo.ID_Leitor = LerIdLeitor();

    Livro livros[MAX_OPCOES];
    int tamanho = CarregarLivros(livros);

    printf("Título do livro:\n");
    const char* isbn = SelecionarLivro(livros, tamanho);
    if (isbn == NULL)
    {
        printf("\nEmpréstimo cancelado.\n");
        return;
    }
    if (ProcurarEmprestimo(emprestimos, isbn) != NULL)
    {
        printf("\n\033[31mEsse livro já está requisitado.\033[m\n");
        EsperarEnter();
        return;
    }
    strcpy(emprestimo.ISBN, isbn);
    DefinirDataAtual(&emprestimo);

    if (!array_push_back(emprestimos, &emprestimo) || !GuardarEmprestimos(emprestimos))
    {
        printf("\n\033[31mErro ao guardar o empréstimo.\033[m\n");
        EsperarEnter();
        return;
    }

    printf("\n\033[32mEmpréstimo criado com sucesso!\033[m\n");
    printf("ID: %d\n", emprestimo.ID_Leitor);
    printf("ISBN: %s\n", emprestimo.ISBN);
    printf("Data: %02d/%02d/%04d\n", emprestimo.dia, emprestimo.mes, emprestimo.ano);
    EsperarEnter();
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
