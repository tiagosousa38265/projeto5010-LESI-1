#ifndef DADOS_H
#define DADOS_H

#include <stdio.h>
#include <stdbool.h>
#include "registos.h"
#include "utils/Array.h"

bool CarregarLeitores(Array* leitores);
bool SalvarLeitor(const Leitor* leitor);
bool CarregarEmprestimos(Array* emprestimos);
bool SalvarEmprestimo(const Emprestimo* emprestimo);
int CarregarLivros(Livro livros[500]);

#endif