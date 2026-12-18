#ifndef CALCULO_TAXAS_H
#define CALCULO_TAXAS_H

#include <time.h>
#include <stdio.h>
#include <stdbool.h>
#include "utils/Array.h"

Array emprestimov(Array* array, int dia, int mes, int ano);
int calculataxa(int id, int dia, int mes, int ano);

#endif