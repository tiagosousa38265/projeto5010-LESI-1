#ifndef RENOVACAO_H
#define RENOVACAO_H

#include <stdbool.h>

#include "registos.h"
#include "utils/Array.h"

Emprestimo* ProcurarEmprestimo(Array* emprestimos, const char* isbn);
bool GuardarEmprestimos(Array* emprestimos);
void RenovarEmprestimo(Array* emprestimos);

#endif
