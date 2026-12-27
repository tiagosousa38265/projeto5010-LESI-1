#include <windows.h>
#include <wchar.h>
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <limits.h>

#include "input.h"

bool LerTecla(KEY_EVENT_RECORD* tecla)
{
    fflush(stdout);
    HANDLE entrada = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD evento;
    DWORD lidos;

    while (true)
    {
        if (!ReadConsoleInputW(entrada, &evento, 1, &lidos))
            return false;

        if (evento.EventType != KEY_EVENT)
            continue;

        if (!evento.Event.KeyEvent.bKeyDown)
            continue;

        *tecla = evento.Event.KeyEvent;
        return true;
    }
}

bool LerInteiro(int* valor)
{
    fflush(stdout);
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

bool LerTexto(char* destino, size_t tamanho)
{
    fflush(stdout);

    if (fgets(destino, (int)tamanho, stdin) == NULL)
        return false;

    size_t fim = strcspn(destino, "\r\n");

    if (destino[fim] == '\0')
    {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            continue;
    }

    destino[fim] = '\0';
    return true;
}

void NormalizarTexto(const wchar_t* origem, wchar_t* destino)
{
    int i = 0;
    while (origem[i] != '\0')
    {
        wchar_t c = origem[i];
        switch (c)
        {
        case L'á':
        case L'à':
        case L'ã':
        case L'â':
            c = 'a';
            break;
        case L'é':
        case L'è':
        case L'ê':
            c = 'e';
            break;
        case L'í':
        case L'ì':
            c = 'i';
            break;
        case L'ó':
        case L'ò':
        case L'õ':
        case L'ô':
            c = 'o';
            break;
        case L'ú':
        case L'ù':
        case L'û':
            c = 'u';
            break;
        case L'ç':
            c = 'c';
            break;
        }

        destino[i] = c;
        i++;
    }
    destino[i] = '\0';
}

bool ContemTexto(const char* textoPretendido, const wchar_t* pesquisa)
{
    wchar_t texto[512];
    wchar_t textoNormalizado[512];
    wchar_t pesquisaNormalizada[150];

    if (MultiByteToWideChar(CP_UTF8, 0, textoPretendido, -1, texto, 512) == 0)
        return false;

    NormalizarTexto(texto, textoNormalizado);
    NormalizarTexto(pesquisa, pesquisaNormalizada);

    return wcsstr(textoNormalizado, pesquisaNormalizada) != NULL;
}