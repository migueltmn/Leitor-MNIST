#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matrix.h"

//========================================================================================//

void imageinfo(FILE *img)
{
    rewind(img);
    char tipo[3];
    int largura, altura, max;

    fscanf(img, "%2s", tipo);
    fscanf(img, "%d %d %d", &largura, &altura, &max);

    printf("Tipo: %s\n", tipo);
    printf("Dimensoes: %d %d\n", largura, altura);
    printf("Valor maximo: %d\n", max);
    rewind(img);
}
//========================================================================================//

Matrix *matrixcreate(FILE *img)
{
    rewind(img);
    Matrix *matrix = malloc(sizeof(Matrix));
    char tipo[3]; int max;

    //Verifica se tudo foi lido corretamente -----------------------------------------------// 
    if(matrix == NULL)
        return NULL;

    fscanf(img, "%2s", tipo); 
    fscanf(img, "%d %d %d", &matrix->coluna, &matrix->linha, &matrix->max);
    fgetc(img);

    size_t tamanho = (size_t)matrix->linha*matrix->coluna; 
    matrix->dados = malloc(tamanho*sizeof(*matrix->dados));

    if(matrix->dados == NULL)
    {
        free(matrix);
        printf("Erro ao gerar bloco de memória [matrixcreate]\n");
        return NULL;
    }
    
    //Preenche a matriz --------------------------------------------------------------------//
    for(int i = 0; i < tamanho; i++)
    {
        unsigned char pixel;
        if(fread(&pixel, sizeof(pixel), 1, img)!=1)
        {
            free(matrix->dados);
            free(matrix);
            return NULL;
        }
        matrix->dados[i] = pixel;
    }
    return matrix;
}
//========================================================================================//

Matrix *matrixprod(const Matrix *matrix_a, const Matrix *matrix_b)
{
    if(matrix_a->coluna != matrix_b->linha)
    { 
        printf("Tamanho de matriz invalida [matrixprod]");
        return NULL;
    }

    Matrix *matrix_c = malloc(sizeof(Matrix));

    matrix_c->linha = matrix_a->linha; 
    matrix_c->coluna = matrix_b->coluna; 
    matrix_c->max = 255;

    size_t quantidade = (size_t)matrix_c->linha*matrix_c->coluna;
    matrix_c->dados = malloc(quantidade*sizeof(matrix_c->dados));
    
    for(int i = 0; i < matrix_c->linha; i++)
    {
        for(int j = 0; j < matrix_c->coluna; j++)
        {
            double soma = 0.0;
            for(int k = 0; k < matrix_a->coluna; k++)
            {
                soma += matrix_a->dados[i*matrix_a->coluna + k]*matrix_b->dados[k*matrix_b->coluna + j];
                matrix_c->dados[i*matrix_c->coluna + j] = soma;
            }
        }
    }
    return matrix_c;
}
//========================================================================================//

//Made by joana (vulgo dr.maranhense)
void matrixsum(Matrix *matrix_a, const Matrix *matrix_b)
{
    for(int i = 0; i < matrix_a->linha; i++){
        for(int j = 0; j < matrix_a->coluna; j++){
            matrix_a->dados[i*matrix_a->coluna + j] += matrix_b->dados[i*matrix_b->coluna + j];

            if(matrix_a->dados[i*matrix_a->coluna + j] > 255)
                matrix_a->dados[i*matrix_a->coluna + j] = 255;
        }
    }
}
//========================================================================================//

void norma(Matrix *matrix){
    for(int i = 0; i < (matrix->linha*matrix->coluna); i++)
    {
            matrix->dados[i] = matrix->dados[i]/matrix->max; 
    }
}
//========================================================================================//

void matrixdisplay(Matrix* matrix)
{
    for(int i = 0; i < matrix->linha; i++)
    {
        for(int j = 0; j < matrix->coluna; j++)
        {
            printf("%.4f ", matrix->dados[i*matrix->coluna + j]);
        }
        printf("\n");
    }
}
//========================================================================================//

void matrixfree(Matrix *matrix)
{
    if(matrix != NULL)
    {
        free(matrix->dados);
        free(matrix);
    }
}
//========================================================================================//

//Made by joana (vulgo dr.maranhense)
void sigmoid(Matrix *matrix)
{
    //float e = e <-- 200 qi

    double e = 2.718281828;

    for(int i = 0; i < matrix->linha; i++){
        for(int j=0; j < matrix->coluna; j++){//                 
            matrix->dados[i*matrix->coluna+j] = (1.0/(1.0 + (pow(e, -(matrix->dados[i*matrix->coluna+j]))))); 
        }                                              //não usamos exp pq Euler nos odeia
    }
}
//========================================================================================//

//Made by fiel gas
int matriz_argmax(const Matrix *m){
	int i, j, coordenada;
	double argmax = 0.0;
	
	for(i=0; i< m->linha; i++){
			for(j=0; j< m->coluna; j++){
				if( (i==0 && j==0) || argmax < (m->dados[i*m->coluna+j])){
				argmax = (m->dados[i*m->coluna+j]);
				coordenada = i*m->coluna+j;
				}
			}
		}
	return coordenada;
}
//========================================================================================//