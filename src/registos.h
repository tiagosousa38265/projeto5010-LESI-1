#ifndef REGISTOS_H
#define REGISTOS_H

typedef struct 
{
    int ID;
    char nome[100];
    char email[100];
} Leitor;

typedef struct 
{
    int ID;
    int ID_Leitor;
    int ano;
    int mes;
    int dia;
    int anofinal;
    int mesfinal;
    int diafinal;
    char ISBN[14];
} Emprestimo;

typedef struct
{
    int ano;
    int mes;
    float taxa_dia;
} Taxa;

typedef struct
{
    char ISBN[14];
    char titulo[150];
    char autor[100];
    char editora[100];
    int ano;
} Livro;

#endif