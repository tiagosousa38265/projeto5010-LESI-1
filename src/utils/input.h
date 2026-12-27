#ifndef INPUT_H
#define INPUT_H

#include <windows.h>
#include <wchar.h>
#include <stdbool.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

bool LerTecla(KEY_EVENT_RECORD* tecla);
bool LerInteiro(int* valor);
bool LerTexto(char* destino, size_t tamanho);
bool ContemTexto(const char* textoPretendido, const wchar_t* pesquisa);
void NormalizarTexto(const wchar_t* origem, wchar_t* destino);

#endif