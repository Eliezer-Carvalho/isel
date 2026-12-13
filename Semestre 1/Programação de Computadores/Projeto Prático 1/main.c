#include <stdio.h> 
#include <windows.h>

// Exercício 1
typedef struct {
    float tempo;
    float tensão;
} Amostra;


// Exercício 2
int func (char nome_file [], int* num_amostras) {

    // Variáveis 
    FILE* ficheiro;
    char buffer [20];

    // Abrir o ficheiro e Sanity Check
    ficheiro = fopen (nome_file, "r");
    if (ficheiro == NULL) {
        printf ("Não foi possível abrir o ficheiro!");
        return 1;
    }   

    /* 
    Quantos valores estão no ficheiro ? O professor na sebenta tem um exemplo usando 'fscanf', mas para mim faz mais sentido usar 'fgets' 
    porque este lê linha a linha, e o num_linhas = num_amostras.

    - Pontos Importantes:
        1. 'fgets' recebe uma espécie de buffer que armazena o valor da linha, e recebe também o tamanho desse buffer (sizeof (buffer));
        2. != NULL, porque se encontrar uma linha vazia, já acabou os exemplos. Isto só funciona porque os exemplos estão todos corridos.
        3. != feof (ficheiro) não foi usado porque este retorna um integer, e 'fgets' retorna um ponteiro, são incomparáveis.
    
    - Testes Importantes:
        1. printf ("%i", *num_amostras); - Colocar na linha 40 do código

    - Cenas Interessantes:
        1. Ao declarar o 'buffer' como um array < 20 índices, a contagem de número de exemplos já não bate certo porque há exemplos que
        ficam overflow porque são maiores que o próprio buffer. Cada índice do array representa um char de cada amostra, ou seja um espaço no teclado. 
    */
    while (fgets (buffer, sizeof (buffer), ficheiro) != NULL) {
        (*num_amostras) ++;
    }
    
    /*
    Criar um array do tipo Amostra que armazene dinâmicamente todos os exemplos;
    */
    Amostra* vetor = malloc (*num_amostras * sizeof (Amostra)); 
    for (int i = *num_amostras; i < (*num_amostras) + 10; ++i) {
        printf ("Tempo: %f | Tensão: %f\n", vetor[i].tempo, vetor[i].tensão);
    }



    /*
    for (int i = 0; i < *len_amostras; ++i) {
        fgets (buffer, sizeof (buffer), ficheiro);
        
        if (i > 1) {
            fscanf (ficheiro, "%f;%f", &vetor[i - 2].tempo, &vetor[i - 2].tensão);
        }
    }
    */


    fclose (ficheiro);
}




int main () {

    SetConsoleOutputCP (CP_UTF8);
    SetConsoleCP (CP_UTF8);


    char path [50];
    
    int num_amostras = 0;
    int* pointer_num_amostras;
    pointer_num_amostras = &num_amostras;


    printf ("Digite o nome do ficheiro a abrir: ");
    scanf ("%s", &path);

    func (path, pointer_num_amostras);

    return 0;
}