#include "registos.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_ID_RELATORIO 99999999
#define MAX_DIAS_RELATORIO 999999
#define MAX_VALOR_CENTIMOS 99999999999999LL

static int escreverLinha(FILE *ficheiro, char tipo, Taxa taxa, int numeroOuID,
    int dias, long long valorCentimos)
{
    return fprintf(ficheiro, "%c|%04d%02d|%08d|%06d|%014lld\n",
    tipo, taxa.ano, taxa.mes, numeroOuID, dias, valorCentimos) >= 0;
}

int gerarFicheiroMultas(const Leitor leitores[], const int diasAtraso[],
    int numLeitores, Taxa taxa)
{
    int penalizados = 0;
    int totalDias = 0;
    char nome[32];
    char temporario[40];

    if (numLeitores < 0 || (numLeitores > 0 && (leitores == NULL || diasAtraso == NULL)))
        return 0;
    if (taxa.ano < 1 || taxa.ano > 9999 || taxa.mes < 1 || taxa.mes > 12)
        return 0;
    double centimos = taxa.taxa_dia * 100.0;
    if (!(centimos >= 0 && centimos <= MAX_VALOR_CENTIMOS))
        return 0;

    long long taxaCentimos = (long long)(centimos + 0.5);

    for (int i = 0; i < numLeitores; i++) {
        if (diasAtraso[i] < 0)
            return 0;
        if (diasAtraso[i] == 0 || taxaCentimos == 0)
            continue;

        if (leitores[i].ID <= 0 || leitores[i].ID > MAX_ID_RELATORIO ||
            diasAtraso[i] > MAX_DIAS_RELATORIO - totalDias)
            return 0;

        penalizados++;
        totalDias += diasAtraso[i];
    }

    if (totalDias > 0 && taxaCentimos > MAX_VALOR_CENTIMOS / totalDias)
        return 0;
    long long totalMultas = totalDias * taxaCentimos;

    snprintf(nome, sizeof nome, "multas_%04d_%02d.txt", taxa.ano, taxa.mes);
    snprintf(temporario, sizeof temporario, "%s.tmp", nome);
    FILE *ficheiro = fopen(temporario, "wbx");
    if (ficheiro == NULL) {
        perror(temporario);
        return 0;
    }

    int sucesso = escreverLinha(ficheiro, 'C', taxa, penalizados, totalDias, totalMultas);

    for (int i = 0; i < numLeitores && sucesso; i++) {
        long long multa = diasAtraso[i] * taxaCentimos;
        if (multa > 0) {
            sucesso = escreverLinha(ficheiro, 'D', taxa, leitores[i].ID,
            diasAtraso[i], multa);
        }
    }

    if (sucesso)
        sucesso = escreverLinha(ficheiro, 'F', taxa, penalizados, totalDias, totalMultas);

    if (fclose(ficheiro) != 0)
        sucesso = 0;

    if (sucesso) {
#ifdef _WIN32
        sucesso = MoveFileExA(temporario, nome, MOVEFILE_REPLACE_EXISTING) != 0;
#else
        sucesso = rename(temporario, nome) == 0;
#endif
    }
    if (!sucesso)
        remove(temporario);

    return sucesso;
}