#include <stdio.h> 
#include <windows.h>

typedef struct {
    float tempo;
    float tensão;
} Amostra;




Amostra* func (char file_name [], int* len_amostras) {

    FILE* ficheiro;
    char buffer [50];


    ficheiro = fopen (file_name, "r");
    if (ficheiro == NULL) {
        printf ("Não foi possível abrir o ficheiro!");
    }   

    /*
    Isto dá para fazer tudo no loop que aparece a seguir.
    */
    
    while (fgets (buffer, sizeof (buffer), ficheiro) != NULL) { //EOF não dá, não percebo porquê
        (*len_amostras) ++; // *len_amostras ++ -> não funciona, são coisas diferentes
    }    
    *len_amostras = *len_amostras - 2; // Porquê ? Porque no ficheiro as duas primeiras linhas não são amostras, a primeira (T, V) e a segunda o número de amostras
    printf ("%i", *len_amostras);
    

    Amostra* vetor; // Criar uma variável Amostra com o nome vetor
    vetor = (Amostra*) malloc (*len_amostras * sizeof (Amostra)); 
    // Estamos a criar dinâmicamente um vetor de Amostras, cada indíce do vetor, passa a ter vetor[i].tempo e vetor[i].tensão


    for (int i = 0; i < *len_amostras; ++i) {
        fgets (buffer, sizeof (buffer), ficheiro);
        
        if (i > 1) {
            fscanf (ficheiro, "%f;%f", &vetor[i - 2].tempo, &vetor[i - 2].tensão);
        }
    }

    fclose (ficheiro);

    return vetor;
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

    Amostra* dados = func (path, pointer_num_amostras);

    printf ("\ndados [10]: tempo: %f | tensão: %f", dados[10].tempo, dados[10].tensão);


    free (dados);


    return 0;
}