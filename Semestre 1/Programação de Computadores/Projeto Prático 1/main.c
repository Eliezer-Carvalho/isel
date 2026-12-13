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

    - Pontos Importantes:
        1. A variável 'vetor' do tipo Amostra vai conter 100 000 amostras onde em cada amostra vamos poder declarar dois valores: tempo e tensão!
        2. A maneira de armazenar os valores nos vetores foi dada pelo professor, na página 75 da sebenta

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



    */
    Amostra* vetor = malloc (*num_amostras * sizeof (Amostra)); // Cria a variável 'vetor' do tipo Amostra com um índice = *num_amostras.

    for (int i = 0; i < *num_amostras; ++i) {
        // Isto funciona porque sabemos previamente a estrutura dos dados.
        fscanf (ficheiro, "%f;%f", &vetor[i].tempo, &vetor[i].tensão);
        
    }

    // free (vetor);
    fclose (ficheiro);
    return 0;
}




int main () {

    SetConsoleOutputCP (CP_UTF8);
    SetConsoleCP (CP_UTF8);


    char path [50];
    
    int num_amostras = 0;
    int* pointer_num_amostras;
    pointer_num_amostras = &num_amostras;


    printf ("Digite o nome do ficheiro a abrir: ");
    /* 
    - Cenas Interessantes 
        1. '%49s' para não permitir overflow e permitir espaço para \0 e outro ponto muito interessante em C é que sempre
        que passamos um vetor para uma função, estamos sempre a passar o seu apontador, por isso '&path' não é necessário. Há compilers que
        aceitam passar de maneira convencional.
    */
    scanf ("%49s", path); 
    
    func (path, pointer_num_amostras);

    return 0;
}