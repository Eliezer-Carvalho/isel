#include "src/projeto_1.h"

#include <stdio.h>
#include <windows.h>


int main () {

    SetConsoleOutputCP (CP_UTF8);
    SetConsoleCP (CP_UTF8);

    char file_path [50];
    int option_1 = 0;
    int num_amostras = 0;

    printf ("Digite um caminho para o ficheiro: ");
    scanf ("%49s", file_path);

    FILE* ficheiro;
    ficheiro = fopen (file_path, "r");
    if (ficheiro == NULL) {
        printf ("Não foi possível abrir o ficheiro!");
        return 1;
    }

    printf ("Tecla 1 - Ler algumas linhas do ficheiro | Tecla 2 - Criar um vetor com todas as amostras do ficheiro: ");
    scanf ("%i", &option_1);

    if (option_1 == 1) {
        int num_linhas;
        printf ("Quantas linhas deseja ler ? ");
        scanf ("%i", &num_linhas);
        escreverLinhas (ficheiro, num_linhas);
    }

    else {

        char file_name [50];
        int num_amostras_save = 0;
        char md;
        char save;

        Amostra* Vetor_Amostras = createVetor (file_path, &num_amostras);
        printf ("\n------------------------------------------------------------------------------------------------------------------------\n");
        
        int option_2 = 0;

        printf ("Deseja criar um ficheiro com o vetor de amostras [Tecla 1] ?\n"); // Ex 3
        printf ("Quer calcular o valor médio do vetor de amostras [Tecla 2] ?\n"); // Ex 4
        printf ("Quer calcular o valor eficaz do vetor de amostras [Tecla 3] ?\n"); // Ex 5
        printf ("Deseja criar um novo vetor adicionando aos valores de tensão uma constante [Tecla 4] ?\n"); // Ex 6
        printf ("Quer calcular os valores máximos e os valores mínimos do vetor de amostras [Tecla 5] ?\n"); // Ex 7
        printf ("Quer calcular o valor da Amplitude Pico a Pico do vetor de amostras [Tecla 6] ?\n"); // Ex 8
        printf ("Deseja criar um novo vetor proveniente da subtração de dois vetores [Tecla 7] ?\n"); // Ex 9
        printf ("Quer calcular a frequência do vetor de amostras [Tecla 8] ?\n"); // Ex 10
        printf ("Deseja filtrar o sinal usando um Filtro Passa-Baixo [Tecla 9] ?\n"); // Ex 11
        scanf ("%i", &option_2);

        if (option_2 == 1) {
            printf ("------------------------------------------------------------------------------------------------------------------------\n");

            printf ("Quantas linhas pretende guardar ? ");
            scanf ("%i", &num_amostras_save);

            printf ("Digite o nome que pretende dar ao ficheiro: ");
            scanf ("%s", file_name);

            printf ("Deseja guardar o ficheiro em formato Markdown [S/N] ? ");
            scanf (" %c", &md);

            saveFicheiro (file_name, num_amostras_save, Vetor_Amostras, md);
        }

        if (option_2 == 2) {
            printf ("------------------------------------------------------------------------------------------------------------------------\n");
            valorMédio (num_amostras, Vetor_Amostras);
        }

        if (option_2 == 3) {
            printf ("------------------------------------------------------------------------------------------------------------------------\n");
            valorEficaz (num_amostras, Vetor_Amostras);
        }

        if (option_2 == 4) {

            float constante = 0;

            printf ("Qual o valor da constante ? ");
            scanf ("%f", &constante);
            
            printf ("Em quantas linhas pretende adicionar %f ? ", constante);
            scanf ("%i", &num_amostras_save);

            printf ("Deseja guardar o ficheiro em formato Markdown [S/N] ? ");
            scanf (" %c", &save);

            Amostra* Vetor_Amostras_Constante = createVetor_const (num_amostras_save, Vetor_Amostras, constante, save);
            free (Vetor_Amostras_Constante);
        }

        if (option_2 == 5) {
            Amostra min, max;
            valormin_valormax (num_amostras, &min, &max, Vetor_Amostras);
        }

        if (option_2 == 6) {
            Amostra min, max;
            valormin_valormax (num_amostras, &min, &max, Vetor_Amostras);
            valorAmp_peak_to_peak (min, max);
        }

        if (option_2 == 7) {
            save = 'N';

            Amostra* Vetor_Amostras_Constante = createVetor_const (num_amostras, Vetor_Amostras, 10, save);
        
            printf ("Em quantas linhas deseja realizar a subtração ? ");
            scanf ("%i", &num_amostras_save);

            printf ("Deseja guardar o ficheiro em formato Markdown [S/N] ? ");
            scanf (" %c", &save);
        
            Amostra* Vetor_Amostras_Subtr = createVetor_subtrair (num_amostras_save, Vetor_Amostras, Vetor_Amostras_Constante, save);
            
            free (Vetor_Amostras_Constante);
            free (Vetor_Amostras_Subtr);
        }
  
        if (option_2 == 8) {
            float hist;
            printf ("Qual o valor de histeresse ? ");
            scanf ("%f", &hist);

            calcFreq (num_amostras, Vetor_Amostras, hist);
        }

        if (option_2 == 9) {

            int nf;
            
            printf ("Qual o valor das amostras mais próximas que quer ter em conta ? ");
            scanf ("%i", &nf);
            
            printf ("Deseja guardar o ficheiro em formato Markdown [S/N] ? ");
            scanf (" %c", &save);

            Amostra* Vetor_Amostras_Filtrado = filtrarNoise (num_amostras, Vetor_Amostras, nf, save);
            free (Vetor_Amostras_Filtrado);
        }

        free (Vetor_Amostras);
    }




    fclose (ficheiro);
    return 0;
}