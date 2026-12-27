#ifndef MENU_H
#define MENU_H

#include <conio.h>
#include <stdbool.h>

#include "registos.h"
#include "utils/Array.h"

void CriarEmprestimo(Array* emprestimos, Array* leitores);
void RegistarLeitor(Array* leitores);
int SelecionarOpcao(const char* opcoes[], int quantidade, bool emMenu);

#endif