#include <stdio.h>

#define VETOR_SIZE 5



void Vetor_Add (float* Vetor1, float* Vetor2, int Vetor_Size) {

    for (int i = 0; i < Vetor_Size; ++i) {

        printf ("%f\n", Vetor1[i]);
    }

}


int main () {

    float Vetor1 [VETOR_SIZE] = {10, 20, 40, 30, 20};
    float Vetor2 [VETOR_SIZE] = {103, 304, 204, 304, 102};


    Vetor_Add (Vetor1, Vetor2, VETOR_SIZE);


    return 0;
}