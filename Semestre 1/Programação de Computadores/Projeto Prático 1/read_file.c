#include <stdio.h>
#include <windows.h>

#define BUFFER_SIZE 50

void escrever_linhas (FILE* ficheiro, int linhas) {

    char buffer [20];

    if (linhas == 0) {
        printf ("Sem linhas para mostrar!");
    }

    else {
        for (int i = 0; i < linhas; ++i) {
            fgets (buffer, BUFFER_SIZE, ficheiro);
            printf ("%s", buffer);
        }
    }
}

int main () {

    // ç, ã.. etc
    SetConsoleOutputCP (CP_UTF8);
    SetConsoleCP (CP_UTF8);

    char path [10];
    char buffer [BUFFER_SIZE];
    int linhas;


    printf ("Indique o nome do ficheiro a ler: ");
    scanf ("%s", &path);

    FILE* ficheiro;
    ficheiro = fopen (path, "r");

    if (ficheiro == NULL) {
        printf ("Erro ao abrir o ficheiro %s! Ou o mesmo não está na mesma pasta que o executável ou está mal escrito!\n", path);
    }
    
    else {
        printf ("Indique o número de linhas que quer escrever no terminal: ");
        scanf ("%i", &linhas);

        escrever_linhas (ficheiro, buffer, linhas);

        fclose (ficheiro);
    }

    return 0;
}


