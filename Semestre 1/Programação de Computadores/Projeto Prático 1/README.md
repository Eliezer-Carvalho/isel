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
<hr>

Esta função, representa o exercício 4 do enunciado. A mesma recebe o <b>número de amostras TOTAL</b>, saliento esta variável porque pode haver alguma confusão com certas variáveis no futuro. Aqui como queremos calcular a média, para o fazer de maneira real temos de saber o número de exemplos existentes. A segunda variável recebe o 'vetor' sobre o qual queremos calcular a média. 

A função usa uma estrutura repetitiva para iterar sobre os valores de tensão do vetor fornecido e depois soma esse valor a uma variável inicializada a 0, <b>sum</b>. No fim calcula a média.

$$
\text {Valor Médio} = \frac {\text{Soma dos Valores de Tensão}} {\text {Número Amostras}}
$$

Em Eletrónica, em valores de tensão AC, é normal e expectável o valor médio rondar o 0. Isto tem a ver com a variação da tensão, do positivo para o negativo.

```c
void valorMédio (int num_amostras, Amostra vetor []);
```
<hr>

Esta função, representa o exercício 5 do enunciado. A mesma recebe o <b>número de amostras TOTAL</b> e o vetor sobre o qual queremos saber o valor eficaz.

O valor eficaz representa a tensão equivalente em DC para aplicar o mesmo consumo térmico que a tensão em AC.

```c
void valorEficaz (int num_amostras, Amostra vetor []);
```
<hr>

Esta função, representa o exercício 6 do enunciado. A mesma recebe uma variável <b>num_amostras</b> que NÃO tem que ser o valor total de amostras. É possível passar um valor inferior. Isto foi criado só para o ficheiro salvo não ficar tão grande. Mais uma vez, implementei nesta função a possibilidade de salvar o ficheiro em formato Markdown.

```c
Amostra* createVetor_const (int num_amostras, Amostra vetor [], float constante, char save);
```
<hr>

Esta função representa o exercício 7 do enunciado. A mesma recebe a variável <b>num_amostras</b> que corresponde ao valor total das amostras. Recebe também apontadores para duas estruturas, <b>min</b> e <b>max</b>, nestas, estarão guardados os valores de tempo e tensão. Recebe também o vetor sobre o qual queremos saber o valor mínimo.

Nesta função usei a terminologia <i>'min -> tensão'</i> que é igual a <i>'(*min).tensão'</i>.

```c
void valormin_valormax (int num_amostras, Amostra* min, Amostra* max, Amostra vetor []);
```
<hr>

Esta função representa o exercício 8 do enunciado. A mesma recebe as duas estruturas criadas com a função anterior.

```c
void valorAmp_peak_to_peak (Amostra min, Amostra max);
```
<hr>

Esta função representa o exercício 9 do enunciado. A mesma recebe o número de amostras que o utilizar pretende subtrair. Recebe também dois vetores para realizar a subtração entre ambos. Retorna um novo vetor que resulta da subtração entre ambos os vetores. Mais uma vez, esta função tem também a opção de criar um ficheiro Markdown que ajuda a perceber a funcionalidade do programa.

```c
Amostra* createVetor_subtrair (int num_amostras, Amostra vetor1 [], Amostra vetor2 [], char save);
```

<hr>

Esta função representa o exercício 10 do enunciado. A mesma recebe o número total de amostras e um vetor.

```c
void calcFreq (int num_amostras, Amostra vetor [], float histeresse);
```

<hr>

Esta função representa o exercício 11 do enunciado. A mesma recebe o número total de amostras e um vetor. Aplica um filtro Passa-Baixo.
```c
Amostra* filtrarNoise (int num_amostras, Amostra vetor [], int nf, char save);

```

<h2> Directory Tree </h2>

```txt
|
├── src/
|  ├── projeto_1.c
|  ├── projeto_1.h
|
├── utils/
|  ├── data.csv
|  ├── enunciado.pdf
|
├── main.c
├── main.exe
```

<h2> Run It Yourself </h2>

```cmd
git clone https://github.com/Eliezer-Carvalho/isel.git
cd isel
cd "Semestre 1"
cd "Programação de Computadores"
cd "Projeto Prático 1"
gcc -Wall -Wextra main.c src/projeto_1.c -o main.exe -lm
```

