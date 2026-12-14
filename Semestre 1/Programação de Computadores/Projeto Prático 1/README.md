<h2> Projeto Prático 1 </h2>

O <b>Projeto Prático 1</b> da disciplina <b>Programação de Computadores</b> consiste num programa que consiga armazenar dados de um ficheiro <i>.csv</i> num vetor alocado dinâmicamente. Este vetor é mais tarde utilizado para realizar vários tipos de cálculos.

<h2> Code Review </h2>

A primeira função, é uma função que não foi solicitada no trabalho mas que decidi criar para eu mesmo conseguir entender com que dados estou a trabalhar. Mais tarde, inseri no programa principal porque achei interessante incluir.

Esta função, recebe como parâmetros uma variável do tipo <b>FILE*</b> e um <b>int</b> que representa o número de linhas que vamos exibir no terminal. Meti o constraint do número de linhas porque o ficheiro original tem 100 000 exemplos e exibir todos no termminal é obra.
```c
void escreverLinhas (FILE* ficheiro, int num_linhas);
```
<hr>

Esta função, representa o exercício 2 do enunciado. A mesma recebe o nome/path do ficheiro a ler e um apontador para uma variável do tipo <b>int</b>.

Esta função, abre o ficheiro (poderia ter passado o ficheiro direto como fiz na função de cima mas o enunciado pede que a função abra o ficheiro, por isso, segui à risca), salta os primeiros 16 bytes do ficheiro (isto porque as duas primeiras linhas não correspondem a amostras reais), percorre o ficheiro linha a linha (fgets) para encontrarmos o valor total de amostras, aloca dinâmicamente um vetor do tamanho do número total das amostras e por fim, volta com o cursor para o inicio do ficheiro (rewind), salta novamente duas linhas (agora usando 'fgets') e insere os valores de tempo e tensão no vetor.

```c
Amostra* createVetor (char nome_file [], int* num_amostras);
```
<hr>

Esta função, representa o exercício 3 do enunciado. A mesma recebe o nome do ficheiro que o utilizar pretende, número de amostras (calculado previamente), o vetor que se pretende usar para escrever os valores no ficheiro e uma variável adicional da minha parte para podermos guardar o ficheiro também em formato Markdown, permitindo assim uma análise mais concisa dos mesmos. Aqui é preciso ter atenção, não é necessário passar o apontador da variável porque aqui não vamos alterar o valor, vamos apenas usá-lo por isso podemos passar o valor cruo. O mesmo se aplica a 'vetor []'.

A função, começa com uma estrutura condicional, percebendo qual o valor de <b>md</b> passado pelo utilizador, se o mesmo for 'S', cria um ficheiro, usa 'strcat' para adicionar o extenso '.md' ao nome do ficheiro e utiliza 'fprintf' para inserir os valores no ficheiro. 'fprintf' é o melhor aqui porque permite formatação das variáveis.

```c
void saveFicheiro (char file_name [], int num_amostras, Amostra vetor [], char md);
```