#ifndef DADOS_H
#define DADOS_H

#include <stdio.h>
#include <stdbool.h>
#include "registos.h"
#include "utils/Array.h"

bool CarregarLeitores(Array* leitores);
bool CarregarEmprestimos(Array* emprestimos);
int CarregarLivros(Livro livros[500]);

#endif