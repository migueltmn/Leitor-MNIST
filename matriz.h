#ifndef MATRIX_H
#define MATRIX_H

typedef struct{
    int linha;
    int coluna;
    double *dados; //row-major dados[i*colunas + j]
} Matriz;

// -> Funções que retornam matrizes <- 
Matriz *matriz_criar(FILE *img);
Matriz *matriz_prod(const Matriz *matriz_a, const Matriz *matrix_b);
Matriz **matriz_peso(FILE *file);

// -> funções de operações com matrizes <-
void matriz_soma(Matriz *matriz_a, const Matriz *matriz_b);
void matriz_norma(Matriz *matriz);
void sigmoid(Matriz *matriz);

// -> Info e operação 
void matriz_liberar(Matriz *matriz);
void matriz_display(Matriz *matriz);
void imagem(FILE *img);
int matriz_argmax(const Matriz *m);
void pula(FILE *file);

#endif