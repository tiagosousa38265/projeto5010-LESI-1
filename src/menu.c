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

static void LimparLinha(int linha)
{
    printf("\033[%d;1H\033[2K", linha);
}

static void PosicionarCursor(int linha, int coluna)
{
    printf("\033[%d;%dH", linha, coluna);
}

static void MostrarCursor(bool mostrar)
{
    mostrar ? printf("\033[?25h") : printf("\033[?25l");
}

// Linha atual do cursor na janela visível (começa em 1, como no ANSI)
static int LinhaAtual()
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

static int LerIdLeitor(Array* emprestimos, Array* leitores)
{
    int id;

    while (true)
    {
        printf("ID do leitor: ");

        if (!LerInteiro(&id))
        {
            printf("\033[31mInsira um valor válido.\033[m\n");
            continue;
        }

        if (id < 0)
        {
            printf("\033[31mIDs negativos não são permitidos! Tente novamente.\033[m\n");
            continue;
        }

        bool idExiste = false;
        for (size_t i = 0; i < leitores->tamanho; i++)
        {
            Leitor* pLeitor = (Leitor*)(array_at(leitores, i));
            if (pLeitor->ID == id)
            {
                idExiste = true;
                break;
            }
        }
        if (!idExiste)
        {
            printf("\033[31mLeitor não encontrado.\033[m\n");
            continue;
        }

        bool jaRequisitou = false;
        for (size_t i = 0; i < emprestimos->tamanho; i++)
        {
            Emprestimo* pEmprestimo = (Emprestimo*)(array_at(emprestimos, i));
            if (id == pEmprestimo->ID_Leitor)
            {
                jaRequisitou = true;
                break;
            }
        }
        if (jaRequisitou)
        {
            printf("\033[31mO Leitor já requisitou um livro!\033[m\n");
            continue;
        }
        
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

void CriarEmprestimo(Array* emprestimos, Array* leitores)
{
    printf("==== NOVO EMPRÉSTIMO ====\n");

    Emprestimo emprestimo = {0};
    emprestimo.ID_Leitor = LerIdLeitor(emprestimos, leitores);

    Livro livros[MAX_OPCOES];
    int tamanho = CarregarLivros(livros);

    printf("Título do livro:\n");
    const char* isbn = SelecionarLivro(livros, tamanho);
    if (isbn == NULL)
    {
        printf("\nEmpréstimo cancelado.\n");
        return;
    }
    strcpy(emprestimo.ISBN, isbn);
    DefinirDataAtual(&emprestimo);

    array_push_back(emprestimos, &emprestimo);
    if (!SalvarEmprestimo(&emprestimo))
    {
        printf("\n\033[31mFalha ao salvar empréstimo. Tente novamente.\033[m\n");
        EsperarEnter();
        return;
    }

    printf("\n\033[32mEmpréstimo criado com sucesso!\033[m\n");
    EsperarEnter();
}

static int GerarIDLeitor(Array* leitores)
{
    int maiorId = 0;
    for (size_t i = 0; i < leitores->tamanho; i++)
    {
        Leitor* pLeitor = (Leitor*)(array_at(leitores, i));
        if (pLeitor->ID > maiorId)
            maiorId = pLeitor->ID;
    }

    return maiorId + 1;
}

void RegistarLeitor(Array* leitores)
{
    printf("==== NOVO LEITOR ====\n");

    Leitor leitor = {0};
    char nome[100];
    char email[100];

    while (true)
    {
        printf("Nome: ");
        if ((!LerTexto(nome, sizeof(nome)) || nome[0] == '\0'))
        {
            printf("\033[31mInsira um valor válido.\033[m\n");
            continue;
        }

        printf("Email: ");
        if (!LerTexto(email, sizeof(email)) || email[0] == '\0')
        {
            printf("\033[31mInsira um valor válido.\033[m\n");
            continue;
        }

        bool emailExiste = false;
        for (size_t i = 0; i < leitores->tamanho; i++)
        {
            Leitor* pLeitor = (Leitor*)(array_at(leitores, i));
            if (strcmp(pLeitor->email, email) == 0)
            {
                emailExiste = true;
                break;
            }
        }
        if (emailExiste)
        {
            printf("\033[31mEste email já foi registado!\033[m\n");
            continue; 
        }

        break;
    }

    leitor.ID = GerarIDLeitor(leitores);
    strcpy(leitor.nome, nome);
    strcpy(leitor.email, email);
    array_push_back(leitores, &leitor);

    if (!SalvarLeitor(&leitor))
    {
        printf("\n\033[31mFalha ao salvar leitor. Tente novamente.\033[m\n");
        EsperarEnter();
        return;
    }

    printf("\n\033[32mLeitor registado com sucesso!\033[m\n");
    EsperarEnter();
}