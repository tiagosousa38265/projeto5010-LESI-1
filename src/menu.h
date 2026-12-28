#ifndef MENU_H
#define MENU_H

#include <conio.h>
#include <stdbool.h>

#include "registos.h"
#include "utils/Array.h"

void CriarEmprestimo(Array* emprestimos);
#define MAX_OPCOES 500

void EsperarEnter(void);
int LerIdLeitor(void);
int SelecionarOpcao(const char* opcoes[], int quantidade, bool emMenu);

#endif