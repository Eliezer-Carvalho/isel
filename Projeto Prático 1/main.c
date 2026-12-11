#include <stdio.h> 
#include <windows.h>

// Exercício Número 1
typedef struct {
    float tempo;
    float tensão;
} Amostra;

// Exercício Número 2
void ex2 (char file_name [], int* len_amostras) {

    char buffer [5];
    
    FILE* ficheiro;
    ficheiro = fopen (file_name, "r");

    if (ficheiro == NULL) {
        printf ("Não foi possível abrir o ficheiro!");
    }   

    while (fgets (buffer, sizeof (buffer), ficheiro) != NULL) { //EOF não dá, não percebo porquê
        (*len_amostras)++;
        printf ("%s", buffer);

        if (*len_amostras > 100) {
            break;
        } 
    }

    // printf ("%i", *len_amostras);
}




int main () {

    char path [50];
    
    int num_amostras = 0;
    int* pointer_num_amostras;
    pointer_num_amostras = &num_amostras;


    printf ("Digite o nome do ficheiro a abrir: ");
    scanf ("%s", &path);

    ex2 (path, pointer_num_amostras);

    return 0;


}