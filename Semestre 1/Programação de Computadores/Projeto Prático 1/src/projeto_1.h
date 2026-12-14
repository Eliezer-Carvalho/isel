#ifndef PC_PROJ_1
#define PC_PROJ_1

#include <stdio.h> //*FILE


// Exercício 1
typedef struct {
    float tempo;
    float tensão;
} Amostra;

// Add On
void escreverLinhas (FILE* ficheiro, int num_linhas);

// Exercício 2
Amostra* createVetor (char nome_file [], int* num_amostras);

// Exercício 3
void saveFicheiro (char file_name [], int num_amostras, Amostra vetor [], char md);

// Exercício 4
void valorMédio (int num_amostras, Amostra vetor []);

// Exercício 5
void valorEficaz (int num_amostras, Amostra vetor []);

// Exercício 6
Amostra* createVetor_const (int num_amostras, Amostra vetor [], float constante, char save);

// Exercício 7
void valormin_valormax (int num_amostras, Amostra* min, Amostra* max, Amostra vetor []);

// Exercício 8
void valorAmp_peak_to_peak (Amostra min, Amostra max);

// Exercício 9
Amostra* createVetor_subtrair (int num_amostras, Amostra vetor1 [], Amostra vetor2 [], char save);

// Exercício 10
void calcFreq (int num_amostras, Amostra vetor [], float histeresse);

// Exercício 11
Amostra* filtrarNoise (int num_amostras, Amostra vetor [], int nf, char save);

#endif