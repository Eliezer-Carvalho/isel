<h2> Descobrir Tamanho de Vetores </h2>

$$
\text {Tamanho do Vetor} = \frac {\text {Tamanho do Vetor em Bytes}} {\text {Tamanho de um Elemento do Vetor em Bytes}}
$$

```c
double Vetor1 [2] = {10, 20}; // double ocupa 8 bytes

printf ("%i", sizeof (Vetor1)); // Output - 16 bytes
printf ("%i", sizeof (Vetor1) / sizeof (Vetor1[0])) // Output - 2
```

