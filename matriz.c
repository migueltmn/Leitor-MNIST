#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matriz.h"


//========================================================================================//

void imagem(FILE *img)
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

Matriz *matriz_criar(FILE *img)
{
    rewind(img);
    Matriz *matriz = malloc(sizeof(Matriz));
    char tipo[3]; int max;

    //Verifica se tudo foi lido corretamente -----------------------------------------------// 
    if(matriz == NULL)
        return NULL;

    fscanf(img, "%2s", tipo); // <- lê e coloca o tipo numa variável descartável
    fscanf(img, "%d %d %d", &matriz->coluna, &matriz->linha, &max);
    fgetc(img);

    size_t tamanho = (size_t)matriz->linha*matriz->coluna; 
    matriz->dados = malloc(tamanho*sizeof(*matriz->dados));

    if(matriz->dados == NULL)
    {
        free(matriz);
        printf("Erro ao gerar bloco de memória [matrixcreate]\n");
        return NULL;
    }
    
    //Preenche a matriz --------------------------------------------------------------------//
    for(int i = 0; i < tamanho; i++)
    {
        unsigned char pixel;
        if(fread(&pixel, sizeof(pixel), 1, img)!=1)
        {
            free(matriz->dados);
            free(matriz);
            return NULL;
        }
        matriz->dados[i] = pixel;
    }
    return matriz;
}
//========================================================================================//

Matriz **matriz_peso(FILE *file){
    if(file == NULL)
        return NULL;
    rewind(file); 
    
    Matriz **matrizes = calloc(4, sizeof(Matriz*));
    if(matrizes == NULL)
        return NULL;
    int camadas;

    pula(file); 
    fscanf(file, "%d", &camadas); 
    pula(file); pula(file);

    Matriz *w1 = malloc(sizeof(Matriz)); Matriz *b1 = malloc(sizeof(Matriz));
    Matriz *w2 = malloc(sizeof(Matriz)); Matriz *b2 = malloc(sizeof(Matriz));

    fscanf(file, "%d %d", &w1->linha, &w1->coluna); 
    b1->linha = w1->linha; b1->coluna = 1;

    w1->dados = malloc((size_t)w1->linha*w1->coluna*sizeof(double));
    b1->dados = malloc((size_t)b1->linha*b1->coluna*sizeof(double));

    for(int i = 0; i < w1->linha; i++){
        for(int j = 0; j < w1->coluna; j++){
            fscanf(file, "%lf", &w1->dados[i*w1->coluna + j]);
        }
    } 
    matrizes[0] = w1;

    for(int i = 0; i < b1->linha; i++){
        for(int j = 0; j < b1->coluna; j++){
            fscanf(file, "%lf", &b1->dados[i*b1->coluna + j]);
        }
    } 
    matrizes[1] = b1;

    pula(file); pula(file);
    fscanf(file, "%d %d", &w2->linha, &w2->coluna); b2->linha = w2->linha; b2->coluna = 1;
    w2->dados = malloc((size_t)w2->linha*w2->coluna*sizeof(double));
    b2->dados = malloc((size_t)b2->linha*b2->coluna*sizeof(double));

    for(int i = 0; i < w2->linha; i++){
        for(int j = 0; j < w2->coluna; j++){
            fscanf(file, "%lf", &w2->dados[i*w2->coluna + j]);
        }
    } 
    matrizes[2] = w2;

    for(int i = 0; i < b2->linha; i++){
        for(int j = 0; j < b2->coluna; j++){
            fscanf(file, "%lf", &b2->dados[1*b2->coluna + j]);
        }
    } 
    matrizes[3] = b2;

    return matrizes;
}
//========================================================================================//

Matriz *matriz_prod(const Matriz *matriz_a, const Matriz *matriz_b)
{
    if(matriz_a->coluna != matriz_b->linha)
    { 
        printf("Tamanho de matriz invalida [matrixprod]");
        return NULL;
    }

    Matriz *matriz_c = malloc(sizeof(Matriz));

    matriz_c->linha = matriz_a->linha; 
    matriz_c->coluna = matriz_b->coluna; 

    size_t quantidade = (size_t)matriz_c->linha*matriz_c->coluna;
    matriz_c->dados = malloc(quantidade*sizeof(matriz_c->dados));
    
    for(int i = 0; i < matriz_c->linha; i++)
    {
        for(int j = 0; j < matriz_c->coluna; j++)
        {
            double soma = 0.0;
            for(int k = 0; k < matriz_a->coluna; k++)
            {
                soma += matriz_a->dados[i*matriz_a->coluna + k]*matriz_b->dados[k*matriz_b->coluna + j];
                matriz_c->dados[i*matriz_c->coluna + j] = soma;
            }
        }
    }
    return matriz_c;
}
//========================================================================================//

//Made by joana vulgo dr.maranhense
void matriz_soma(Matriz *matriz_a, const Matriz *matriz_b)
{
    for(int i = 0; i < matriz_a->linha; i++){
        for(int j = 0; j < matriz_a->coluna; j++){
            matriz_a->dados[i*matriz_a->coluna + j] += matriz_b->dados[i*matriz_b->coluna + j];

            if(matriz_a->dados[i*matriz_a->coluna + j] > 255)
                matriz_a->dados[i*matriz_a->coluna + j] = 255;
        }
    }
}
//========================================================================================//

void matriz_norma(Matriz *matriz)
{
    for(int i = 0; i < (matriz->linha*matriz->coluna); i++)
    {
            matriz->dados[i] = matriz->dados[i]/255; 
    }
}
//========================================================================================//

void matriz_display(Matriz* matriz)
{
    for(int i = 0; i < matriz->linha; i++)
    {
        for(int j = 0; j < matriz->coluna; j++)
        {
            printf("%.4f ", matriz->dados[i*matriz->coluna + j]);
        }
        printf("\n");
    }
}
//========================================================================================//

void matriz_liberar(Matriz *matriz)
{
    if(matriz != NULL)
    {
        free(matriz->dados);
        free(matriz);
    }
}
//========================================================================================//

//Made by joana vulgo dr.maranhense
void sigmoid(Matriz *matriz)
{
    //float e = e <-- 200 qi

    double e = 2.718281828;

    for(int i = 0; i < matriz->linha; i++){
        for(int j=0; j < matriz->coluna; j++){//                 
            matriz->dados[i*matriz->coluna+j] = (1.0/(1.0 + (pow(e, -(matriz->dados[i*matriz->coluna+j]))))); 
        }                                              //não usamos exp pq Euler nos odeia
    }
}
//========================================================================================//

//Made by fiel gas
int matriz_argmax(const Matriz *m){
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

void pula(FILE *file)
{
    int c;
    while((c = fgetc(file)) != '\n' && c != EOF);
}