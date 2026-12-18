#ifndef REGISTOS_H
#define REGISTOS_H

typedef struct 
{
    int ID;
    const char* nome;
    const char* email;
} Leitor;

typedef struct 
{
    int ID;
    int ano;
    int mes;
    int dia;
    int anofinal;
    int mesfinal;
    int diafinal;
    int ISBN;
} Emprestimo;

typedef struct
{
    int ano;
    int mes;
    float taxa_dia;
} Taxa;

#endif