#include "projeto_1.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


// Add On
void escreverLinhas (FILE* ficheiro, int linhas) {

    char buffer [20];

    if (linhas == 0) {
        printf ("Sem linhas para mostrar!");
    }

    else {
        for (int i = 0; i < linhas; ++i) {
            fgets (buffer, sizeof (buffer), ficheiro);
            printf ("%s", buffer);
        }
    }
}


// Exercício 2
Amostra* createVetor (char nome_file [], int* num_amostras) {

    // Variáveis 
    FILE* ficheiro;
    char buffer [20];

    // Abrir o ficheiro e Sanity Check
    ficheiro = fopen (nome_file, "r");
    if (ficheiro == NULL) {
        printf ("Não foi possível abrir o ficheiro!");
        return NULL;
    }   

    else {
        /* 
        Quantos valores estão no ficheiro ? O professor na sebenta tem um exemplo usando 'fscanf', mas para mim faz mais sentido usar 'fgets' 
        porque este lê linha a linha, e o num_linhas = num_amostras.

        - Pontos Importantes:
            1. 'fseek' pode ser usado aqui se soubermos o número de bytes, neste caso sabemos, 6 + 1 (/n) + 8 + 1 (/n) = 16.
            2. 'fgets' recebe uma espécie de buffer que armazena o valor da linha, e recebe também o tamanho desse buffer (sizeof (buffer));
            3. != NULL, porque se encontrar uma linha vazia, já acabou os exemplos. Isto só funciona porque os exemplos estão todos corridos.
            4. != feof (ficheiro) não foi usado porque este retorna um integer, e 'fgets' retorna um ponteiro, são incomparáveis.
        
        - Testes Importantes:
            1. printf ("%i", *num_amostras); - Colocar na linha 40 do código

        - Cenas Interessantes:
            1. Ao declarar o 'buffer' como um array < 20 índices, a contagem de número de exemplos já não bate certo porque há exemplos que
            ficam overflow porque são maiores que o próprio buffer. Cada índice do array representa um char de cada amostra, ou seja um espaço no teclado. 
            2. Também é possível utilizar 'fgets' para saltar as duas primeiras linhas do ficheiro, como o professor na sebenta tem
            'fseek' vou utilizar o mesmo.    
        */
        fseek (ficheiro, 16, SEEK_SET); 

        while (fgets (buffer, sizeof (buffer), ficheiro) != NULL) {
            (*num_amostras) ++;
        }
   
        /*
        Criar um array do tipo Amostra que armazene dinâmicamente todos os exemplos;

        - Pontos Importantes:
            1. Tal como referi no comentário anterior, 'fgets' também permite saltar duas linhas. Aqui utilizo essa forma.
            2. A variável 'vetor' do tipo Amostra vai conter 100 000 amostras onde em cada amostra vamos poder declarar dois valores: tempo e tensão!
            3. A maneira de armazenar os valores nos vetores foi dada pelo professor, na página 75 da sebenta

        - Testes Importantes:
            1. Correr o seguinte código mostra o quão frágil pode ser, pois este código passa certinho no GCC compiler mas está errado.
            
            for (int i = *num_amostras; i < (*num_amostras) + 10; ++i) {
                printf ("Tempo: %f | Tensão: %f\n", vetor[i].tempo, vetor[i].tensão);

            2. O seguinte código explica muito bem a diferença entre 'malloc' e 'calloc'. As duas primeiras linhas do Output
            contêm valores estranhos, isto porque 'malloc' apenas reserva um bloco de memória, mas não o inicializa! Por isso, podem surgir valores
            de variáveis antigas.
            Na outra vertente, 'calloc' reserva um bloco de memória e inicializa todos os valores a 0!

            Amostra* vetor = malloc (*num_amostras * sizeof (Amostra)); 
            for (int i = 0; i < 5; ++i) {
                printf ("Tempo: %f | Tensão: %f\n", vetor[i].tempo, vetor[i].tensão);
            }
            Output:
                Tempo: -1984318930944.000000 | Tensão: 0.000000
                Tempo: -1988194467840.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
        
            //////////////////////////////////////////////////////////////////////////////////7
            
            Amostra* vetor = calloc (*num_amostras * sizeof (Amostra), sizeof (Amostra)); 
            for (int i = 0; i < 5; ++i) {
                printf ("Tempo: %f | Tensão: %f\n", vetor[i].tempo, vetor[i].tensão);
            }
            Output:
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000
                Tempo: 0.000000 | Tensão: 0.000000

            3. O seguinte código imprime no terminal os vetores:
            
            for (int i = 0; i < 10; ++i) {
                printf ("Tempo: %f | Tensão: %f\n", vetor[i].tempo, vetor[i].tensão);
            }
        */
        Amostra* vetor = malloc (*num_amostras * sizeof (Amostra)); // Cria a variável 'vetor' do tipo Amostra com um índice = *num_amostras.
        if (vetor == NULL) {
            printf ("Não foi possível criar o vetor com a dimensão pretendida!");
            // Aqui não consigo 'return 1' porque a função tem de retornar um tipo Amostra.
        }


        rewind (ficheiro); // Permite voltar ao início do ficheiro - Página 77 da Sebenta
        fgets (buffer, sizeof (buffer), ficheiro);
        fgets (buffer, sizeof (buffer), ficheiro);
        
        for (int i = 0; i < *num_amostras; ++i) {
            // Isto funciona porque sabemos previamente a estrutura dos dados. valor;valor
            fscanf (ficheiro, "%f;%f", &vetor[i].tempo, &vetor[i].tensão);    
        }
    
        printf ("Foi alocado dinâmicamente um vetor de tamanho %i.", *num_amostras);
        // free (vetor);
        fclose (ficheiro);
        return vetor;
    }
}


// Exercício 3
void saveFicheiro (char file_name [], int num_amostras, Amostra vetor [], char md) {

    /*
    Guardar o vetor de amostras num ficheiro. Esta função permite guardar os valores em formato tradicional (txt) ou em formato
    markdown (md) que permite uma melhor visão em termos tabulares

    - Pontos Importantes
        1. 'fprintf' para este caso é melhor do que 'fputs' porque este mesmo não permite formatação.
        2. Uso de <string.h> para concatenar extensões aos nomes dos ficheiros com 'strcat'.

    - Warnings
        1. Eu não sei se devo fechar o ficheiro depois de o criar ou se é só quando se abre ficheiros existentes.
    */

    if (md == 'S') { // Se md for true

        FILE* ficheiro;
        strcat (file_name, ".md");
        ficheiro = fopen (file_name, "w");

        fprintf (ficheiro, "|| Tempo | Tensão |\n|:----:|:----:|:----:|\n");

        for (int i = 0; i < num_amostras; ++i) {
            fprintf (ficheiro, "| Vetor [%i] | %f | %f |\n", i, vetor[i].tempo, vetor[i].tensão);
        }
    }

    else { // Se md NÃO for true

        FILE* ficheiro;
        strcat (file_name, ".txt");
        ficheiro = fopen (file_name, "w");

        for (int i = 0; i < num_amostras; ++i) {
            fprintf (ficheiro, "Vetor [%i]: Tempo: %f | Tensão: %f\n", i, vetor[i].tempo, vetor[i].tensão);
        }
    }

    printf ("Ficheiro %s salvo!\n", file_name);
}


// Exercício 4
void valorMédio (int num_amostras, Amostra vetor []) {
    /*
    A média pode ser dada pela divisão de 1/num_amostras x Somatório dos valores de i (Vi) começando em i = 1 e terminando em num_amostras.
    Convertendo matemática para programação, um somatório é apenas um estrutura repetitiva 'for'. 
    */

    float valor_mean;
    float sum = 0;

    for (int i = 0; i < num_amostras; ++i) {
        sum += vetor[i].tensão; 
    }

    // É POR ESTE MOTIVO QUE C TEM DE SER BOMBARDEADO, como é que '1 / num_amostras * sum' dá 0 e '1.0f / num_amostras * sum' dá tudo correto ? 
    // C internamente poderia converter o 1 para float
    valor_mean = sum / num_amostras;

    printf ("O vetor (até um total de %i amostras) tem uma média de tensão de %.4f volts!\n", num_amostras, valor_mean);
}


// Exercício 5
void valorEficaz (int num_amostras, Amostra vetor []) {
    /*
    Root Mean Square ou em Eletrónica Valor Eficaz simboliza a tensão necessária em DC para aplicar o mesmo efeito térmico que em AC. (Se A MeMóRiA não me falha)
    RMS é a raiz de 1/num_amostras * Somatório do valor ao quadrado de i, até num_amostras começando em 1.
    */

    float rms;
    float sum;

    for (int i = 0; i < num_amostras; ++i) {
        sum += vetor[i].tensão * vetor[i].tensão;
    }
    rms = sqrt (sum / num_amostras);

    printf ("O vetor (até um total de %i amostras) tem um valor eficaz de %.2f volts!\n", num_amostras, rms);
}


// Exercício 6
Amostra* createVetor_const (int num_amostras, Amostra vetor [], float constante, char save) {
    
    Amostra* new_vetor = malloc (num_amostras * sizeof (Amostra)); // Aqui cometi o erro de colocar 'sizeof (float)'
    if (new_vetor == NULL) {
        printf ("Não foi possível criar o vetor com a dimensão pretendida!");
        // Aqui não consigo 'return 1' porque a função tem de retornar um tipo Amostra.
    }

    /*
    O novo vetor tem o mesmo tempo, a tensão é que recebe um ligeiro offset, por isso, tempo == tempo, tensão == tensão + offset.
    */
    for (int i = 0; i < num_amostras; ++i) {
        new_vetor[i].tempo = vetor[i].tempo;
        new_vetor[i].tensão = vetor[i].tensão + constante;
    }

    /*
    Opção de salvar para ver as diferenças em Markdown entre o vetor original e o novo vetor!
    */
    if (save == 'S') {
        FILE* ficheiro;
        ficheiro = fopen ("dados_offset.md", "w");

        fprintf (ficheiro, "|| Tempo | Tensão | Tensão + Constante\n|:----:|:----:|:----:|:----:|\n");
        for (int i = 0; i < num_amostras; ++i) {
            fprintf (ficheiro, "| Vetor [%i] | %f | %f | %f |\n", i, vetor[i].tempo, vetor[i].tensão, new_vetor[i].tensão);
        }

        printf ("Ficheiro 'dados_offset.md' guardado com successo!\n");
    }

    return new_vetor;
}


// Exercício 7
void valormin_valormax (int num_amostras, Amostra* min, Amostra* max, Amostra vetor []) {
    /*
    Aqui convém passar, o número de amostras real, e não apenas um teste.
    Também é importante explicar o porquê de 'void' e não 'Amostras', isto porque eu passando apontadores, já estou a alterar os valores da struct
    por isso posso declarar fora da função, passo por referência e não por valor e altero sem ter de retornar nada porque declarei as estruturas fora.

    - Pontos Importantes
        1. '*min.tempo' não funciona, porque '*min' aponta para o apontador da struct e nós queremos aceder aos valores dentro da struct, é diferente.
        2. 'max -> tempo' = '(*max).tempo'
    */

    float buffer_min = vetor[0].tensão;
    float buffer_max = vetor[1].tensão;

    for (int i = 0; i < num_amostras; ++i) {
        
        if (vetor[i].tensão < buffer_min ) {
            min -> tensão = vetor[i].tensão;
            min -> tempo = vetor[i].tempo;
            buffer_min = vetor[i].tensão; // Atualizar o buffer se não, só se compara uma vez.
        }

        else if (vetor[i].tensão > buffer_max) {
            max -> tensão = vetor[i].tensão;
            max -> tempo = vetor[i].tempo;
            buffer_max = vetor[i].tensão; // Atualizar o buffer se não, só se compara uma vez.
        }
    }

    printf ("Instante Valor Minímo: %f | Valor Minínimo: %f\n", min -> tempo, min -> tensão);
    printf ("Instante Valor Máximo: %f | Valor Máximo ou Valor de Pico: %f\n", max -> tempo, max -> tensão);
}


// Exercício 8
void valorAmp_peak_to_peak (Amostra min, Amostra max) {
    /*
    Este exercício pede a diferença entre o valor máximo e o valor minímo, que numa tensão é o valor pico a pico.
    O valor de pico a pico também pode ser calculado usando o valor de pico x 2. Porque valor max - valor min, sendo que este valor min é sempre negativo,
    torna-se em valor max + valor min.
    */
    float peak = max.tensão - min.tensão;
    printf ("O valor pico a pico é %f.\n", peak);
}

// Exercício 9
Amostra* createVetor_subtrair (int num_amostras, Amostra vetor1 [], Amostra vetor2 [], char save) {

    Amostra* vetor_new = malloc (num_amostras * sizeof (Amostra));
    if (vetor_new == NULL) {
        printf ("Não foi possível criar o vetor com a dimensão pretendida!");
        // Aqui não consigo 'return 1' porque a função tem de retornar um tipo Amostra.
    }

    for (int i = 0; i < num_amostras; ++i) {
        /*
        Aqui surgiu-me a dúvida do porquê de poder fazer isto numas funções acima 'vetor -> tempo' e aqui poder fazer 'vetor[i].tempo' e
        a razão é porque [] já desferencia o apontador, é igual a (*vetor).
        */
        vetor_new[i].tempo = vetor1[i].tempo;
        vetor_new[i].tensão = vetor2[i].tensão - vetor1[i].tensão;
    }

     /*
    Opção de salvar para ver as diferenças em Markdown entre o vetor original e o novo vetor!
    */
    if (save == 'S') {
        FILE* ficheiro;
        ficheiro = fopen ("dados_sub2vetores.md", "w");

        fprintf (ficheiro, "|| Tempo | Tensão Vetor 1| Tensão Vetor 2 | Tensão Vetor 3\n|:----:|:----:|:----:|:----:|:----:|\n");
        for (int i = 0; i < num_amostras; ++i) {
            fprintf (ficheiro, "| Vetor [%i] | %f | %f | %f | %f |\n", i, vetor_new[i].tempo, vetor1[i].tensão, vetor2[i].tensão, vetor_new[i].tensão);
        }

        printf ("Ficheiro 'dados_sub2vetores.md' guardado com successo!\n");
    }

    return vetor_new;
}


void calcFreq (int num_amostras, Amostra vetor [], float histerese) {

    int contador = 0;
    bool estado_negativo = false;

    for (int i = 0; i < num_amostras; ++i) {

        if (vetor[i].tensão < - histerese) {
            estado_negativo = true;
        }

        if (estado_negativo && vetor[i].tensão >= histerese) {
            contador++;
            estado_negativo = false;
        }
    }

    float freq = contador / vetor[num_amostras - 1].tempo;

    printf ("A frequência do sinal é %.1f hz!\n", freq);
}


Amostra* filtrarNoise (int num_amostras, Amostra vetor [], int nf, char save) {

    Amostra* vetor_filtro = malloc (num_amostras * sizeof (Amostra));
    if (vetor_filtro == NULL) {
        printf ("Não foi possível criar o vetor com a dimensão pretendida!");
    }

    for (int i = 0; i < num_amostras; i++) {
        float sum = 0.0f;

        // Caso 1: início do vetor
        if (i < nf) {

            for (int k = 0; k <= i + nf; k++) {
                sum += vetor[k].tensão;
            }

            vetor_filtro[i].tensão = sum / (i + nf + 1);
        }

        // Caso 2: meio do vetor
        else if (i >= nf && i < num_amostras - nf) {

            for (int k = i - nf; k <= i + nf; k++) {
                sum += vetor[k].tensão;
            }

            vetor_filtro[i].tensão = sum / (2 * nf + 1);
        }

        // Caso 3: fim do vetor
        else {

            for (int k = i - nf; k < num_amostras; k++) {
                sum += vetor[k].tensão;
            }

            vetor_filtro[i].tensão = sum / (nf + num_amostras - i);
        }

        vetor_filtro[i].tempo = vetor[i].tempo;
    }


    if (save == 'S') {
        FILE* ficheiro;
        ficheiro = fopen ("dados_vetor_filtro.md", "w");

        fprintf (ficheiro, "|| Tempo | Tensão Vetor | Tensão Vetor Filtrado |\n|:----:|:----:|:----:|:----:|\n");
        for (int i = 0; i < num_amostras; ++i) {
            fprintf (ficheiro, "| Vetor [%i] | %f | %f | %f |\n", i, vetor_filtro[i].tempo, vetor[i].tensão, vetor_filtro[i].tensão);
        }

        printf ("Ficheiro 'dados_vetor_filtro.md' guardado com successo!\n");
    }

    return vetor_filtro;
}

/*
int main () {

    SetConsoleOutputCP (CP_UTF8);
    SetConsoleCP (CP_UTF8);

    char path [50];
    char save_file_name [50];
    char md; // Para guardar o vetor original
    char save = 'S'; // Para guardar o vetor novo
    
    int num_amostras = 0;
    int* pointer_num_amostras;
    pointer_num_amostras = &num_amostras;

    Amostra max, min;

    printf ("Digite o nome do ficheiro a abrir: ");
    
    - Cenas Interessantes 
        1. '%49s' para não permitir overflow e permitir espaço para \0 e outro ponto muito interessante em C é que sempre
        que passamos um vetor para uma função, estamos sempre a passar o seu apontador, por isso '&path' não é necessário. Há compilers que
        aceitam passar de maneira convencional.
    
    scanf ("%49s", path); 
    
    Amostra* Vetor_Amostras = func (path, pointer_num_amostras);

    printf ("Digite o nome do ficheiro para guardar o mesmo: ");
    scanf ("%49s", save_file_name);
    printf ("Deseja o ficheiro em formato Markdown [S/N] ? ");
    scanf (" %c", &md); // Aqui tem de ter espaço, se não estamos a consumir o \0 do scanf anterior.

    // Para ficheiros '.md' aconselho não guardar todas as amostras porque depois fica dificil compilar em Markdown
    saveFicheiro (save_file_name, num_amostras, Vetor_Amostras, md);
    
    // Valor Médio
    
    valorMean (20, Vetor_Amostras);
    RMS (20, Vetor_Amostras);

    Amostra* New_Vetor_Amostras = add_const (10, Vetor_Amostras, 5.0, save);

    min_max (num_amostras, &min, &max, Vetor_Amostras);

    peak_to_peak (min, max);

    Amostra* New_Vetor_Sub = subtrarirAmostras (10, Vetor_Amostras, New_Vetor_Amostras, save);

    calcFrequencia (num_amostras, Vetor_Amostras, 5);

    Amostra* New_Vetor_Filtro = filtrarRuido (10, Vetor_Amostras, 5, save);

    free (Vetor_Amostras);
    free (New_Vetor_Amostras);
    return 0;
}
*/