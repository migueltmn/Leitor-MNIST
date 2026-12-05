#ifndef MATRIX_H
#define MATRIX_H

typedef struct{
    int linha;
    int coluna;
    int max; 
    double *dados; //row-major dados[i*colunas + j]
} Matrix;

// -> Funções que retornam matrizes <- 
Matrix *matrixcreate(FILE *img);
Matrix *matrixprod(const Matrix *matrix_a, const Matrix *matrix_b);

// -> funções de operações com matrizes <-
void matrixsum(Matrix *matrix_a, const Matrix *matrix_b);
void norma(Matrix *matrix);
void sigmoid(Matrix *matrix);

// -> Info e operação 
void matrixfree(Matrix *matrix);
void matrixdisplay(Matrix *matrix);
void imageinfo(FILE *img);
int matriz_argmax(const Matrix *m);

//FAZER -> matrixpeso(FILE *arquivo);

#endif