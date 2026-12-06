#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "matriz.h"

//========================================================================================//

void imagem(FILE *img)
{
    if(img == NULL)
        return;

    rewind(img);
    char tipo[3];
    int largura, altura, max;

    if(fscanf(img, "%2s", tipo)!= 1 || fscanf(img, "%d %d %d", &largura, &altura, &max) != 3)
    {
        fprintf(stderr, "Erro ao ler cabecalho [imagem]\n");
        return;
    }

    printf("Tipo: %s\n", tipo);
    printf("Dimensoes: %d %d\n", largura, altura);
    printf("Valor maximo: %d\n", max);
    rewind(img);
}
//========================================================================================//

Matriz *matriz_criar(FILE *img)
{
    if(img == NULL)
        return NULL;

    rewind(img);
    Matriz *matriz = malloc(sizeof(Matriz));
    char tipo[3]; int max;

    //Verifica se tudo foi lido corretamente..............................................// 
    if(matriz == NULL)
        return NULL;

    if(fscanf(img, "%2s", tipo) != 1 || tipo[0] != 'P' || tipo[1] != '5' ||
    fscanf(img, "%d %d %d", &matriz->coluna, &matriz->linha, &max) != 3 || matriz->linha <= 0 ||
    matriz->coluna <= 0 || max != 255)
    {
        fprintf(stderr, "Cabecalho PGM invalido [matriz_criar]\n");
        free(matriz);
        return NULL;
    }
    fgetc(img); // consome o \n antes dos dados para evitar problemas

    size_t tamanho = (size_t)matriz->linha*matriz->coluna; 
    matriz->dados = malloc(tamanho*sizeof(*matriz->dados));

    if(matriz->dados == NULL)
    {
        free(matriz);
        printf("Erro ao gerar bloco de memória [matrixcreate]\n");
        return NULL;
    }
    
    //Preenche a matriz..................................................................//
    for(size_t i = 0; i < tamanho; i++)
    {
        unsigned char pixel;
        if(fread(&pixel, sizeof(pixel), 1, img)!=1)
        {
            fprintf(stderr, "Imagem incompleta [matriz_criar]\n");
            free(matriz->dados);
            free(matriz);
            return NULL;
        }
        matriz->dados[i] = pixel;
    }

    return matriz;
}
//========================================================================================//

Matriz **matriz_peso(FILE *file)
{
    if(file == NULL)
        return NULL;
    rewind(file); 
    
    Matriz **matrizes = calloc(4, sizeof(Matriz*)); 
    Matriz *w1 = calloc(1, sizeof(Matriz)); Matriz *b1 = calloc(1, sizeof(Matriz));
    Matriz *w2 = calloc(1, sizeof(Matriz)); Matriz *b2 = calloc(1, sizeof(Matriz));
    int camadas = 0;
 
    if(matrizes == NULL || w1 == NULL || b1 == NULL || w2 == NULL || b2 == NULL)
        goto erro; //vai para um erro genérico na linha que pode ser usado em multiplos casos
 
    pula(file); 
    if(fscanf(file, "%d", &camadas) != 1 || camadas != 2) 
        goto erro;

    if(pula(file)) goto erro; 
    pula(file);  // (1)             
    // pula a linha do 2    | pula o comentário
 
    if(fscanf(file, "%d %d", &w1->linha, &w1->coluna) != 2 || w1->linha <= 0 || w1->coluna <= 0)
        goto erro;
    b1->linha = w1->linha; b1->coluna = 1; //deixa b do formato certo para a soma
    
    w1->dados = malloc((size_t)w1->linha*w1->coluna*sizeof(double));
    b1->dados = malloc((size_t)b1->linha*b1->coluna*sizeof(double));

    if(w1->dados == NULL || b1->dados == NULL)
        goto erro;
 
    for(int i = 0; i < w1->linha; i++){
        for(int j = 0; j < w1->coluna; j++){
            if(fscanf(file, "%lf", &w1->dados[i*w1->coluna + j]) != 1)
                goto erro;
        }
    } 
 
    for(int i = 0; i < b1->linha; i++){
        for(int j = 0; j < b1->coluna; j++){
            if(fscanf(file, "%lf", &b1->dados[i*b1->coluna + j]) != 1)
                goto erro;
        }
    } 
 
    if(pula(file)) goto erro; 
    pula(file); //(2), mesma lógica e intenção do (1)

    if(fscanf(file, "%d %d", &w2->linha, &w2->coluna) != 2 || w2->linha <= 0 || w2->coluna != w1->linha)
        goto erro;
    b2->linha = w2->linha; b2->coluna = 1;
 
    w2->dados = malloc((size_t)w2->linha*w2->coluna*sizeof(double));
    b2->dados = malloc((size_t)b2->linha*b2->coluna*sizeof(double));

    if(w2->dados == NULL || b2->dados == NULL)
        goto erro;
 
    for(int i = 0; i < w2->linha; i++){
        for(int j = 0; j < w2->coluna; j++){
            if(fscanf(file, "%lf", &w2->dados[i*w2->coluna + j]) != 1)
                goto erro;
        }
    } 
 
    for(int i = 0; i < b2->linha; i++){
        for(int j = 0; j < b2->coluna; j++){
            if(fscanf(file, "%lf", &b2->dados[i*b2->coluna + j]) != 1)
                goto erro;
        }
    } 
 
    if(pula(file)) goto erro;
 
    matrizes[0] = w1; matrizes[1] = b1; matrizes[2] = w2; matrizes[3] = b2; //coloca tudo no array
    return matrizes;
 
    erro:
    fprintf(stderr, "Erro ao ler o arquivo de pesos [matriz_peso]\n");
    matriz_liberar(w1); matriz_liberar(b1); matriz_liberar(w2); matriz_liberar(b2);
    free(matrizes);
    return NULL;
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
    if(matriz_c == NULL)
        return NULL;

    matriz_c->linha = matriz_a->linha; 
    matriz_c->coluna = matriz_b->coluna; 

    size_t quantidade = (size_t)matriz_c->linha*matriz_c->coluna;
    matriz_c->dados = malloc(quantidade*sizeof(*matriz_c->dados));
    if(matriz_c->dados == NULL)
    {
        free(matriz_c);
        return NULL;
    }
    
    for(int i = 0; i < matriz_c->linha; i++)
    {
        for(int j = 0; j < matriz_c->coluna; j++)
        {
            double soma = 0.0;
            for(int k = 0; k < matriz_a->coluna; k++)
            {
                soma += matriz_a->dados[i*matriz_a->coluna + k]*matriz_b->dados[k*matriz_b->coluna + j];
            }
            matriz_c->dados[i*matriz_c->coluna + j] = soma;
        }
    }
    return matriz_c;
}
//========================================================================================//

//Made by joana vulgo dr.maranhense
void matriz_soma(Matriz *matriz_a, const Matriz *matriz_b){
     if(matriz_a == NULL || matriz_b == NULL ||
        matriz_a->linha != matriz_b->linha || matriz_a->coluna != matriz_b->coluna)
    {
        fprintf(stderr, "Tamanho de matriz invalida [matriz_soma]\n");
        return;
    }

    for(int i = 0; i < matriz_a->linha; i++){
        for(int j = 0; j < matriz_a->coluna; j++){
            matriz_a->dados[i*matriz_a->coluna + j] += matriz_b->dados[i*matriz_b->coluna + j];
        }
    }
}
//========================================================================================//

void matriz_norma(Matriz *matriz)
{
    if(matriz == NULL)
        return;

    for(int i = 0; i < (matriz->linha*matriz->coluna); i++)
    {
            matriz->dados[i] = matriz->dados[i]/255; 
    }
}
//========================================================================================//

void matriz_display(Matriz* matriz)
{
    if(matriz == NULL)
        return;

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
void sigmoid(Matriz *matriz){
    if(matriz == NULL)
        return;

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
int argmax(const Matriz *m){
	int i, j, coordenada = 0;
	double argmax = 0.0;

    if(m == NULL)
		return -1; //-1 em caso de erro pois para não confundir com uma resposta
	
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

int pula(FILE *file)
{
    int c, sobrou = 0;
    while((c = fgetc(file)) != '\n' && c != EOF)
    {
        if(c != ' ' && c != '\t' && c != '\r')
            sobrou = 1;
    }
    return sobrou;
}

//========================================================================================//

void prever()
{
    int acertos = 0;
    int total = 0;
    int falhas = 0;
    int confusao[10][10] = {0};
    char caminho[256];
    int valor;

    FILE *lista = fopen("dados/lista.txt", "r");
    FILE *peso = fopen("dados/pesos.txt", "r");
    if(lista == NULL || peso == NULL)
    {
        printf("Erro ao abrir a lista [prever]\n");
        if(lista != NULL)
            fclose(lista);
        if(peso != NULL)
            fclose(peso);
        return;
    }

    Matriz **pesos = matriz_peso(peso);
    if(pesos == NULL)
    {
        printf("Erro ao carregar pesos [prever]\n");
        fclose(lista);
        fclose(peso);
        return;
    }

    //.........................................................................................//
    while(fscanf(lista, "%255s %d", caminho, &valor) == 2)
    {
        if(fscanf(lista, "%255s %d", caminho, &valor) != 2)
        {
            printf("Erro ao ler lista [prever]\n");
            break;
        }
        
        FILE *img = fopen(caminho, "rb");

        if(img == NULL)
        {
            printf("Erro ao abrir a imagem\n"); 
            falhas++;
            continue;
        }

        Matriz *matriz_img = matriz_criar(img);
        fclose(img);

        if(matriz_img == NULL || matriz_img->linha*matriz_img->coluna != pesos[0]->coluna)
        {
            printf("Imagem invalida: %s\n", caminho);
            matriz_liberar(matriz_img);
            falhas++;
            continue;
        }

        total++;

        matriz_norma(matriz_img);
        matriz_img->linha = pesos[0]->coluna; matriz_img->coluna = 1; 

        Matriz *matriz_z2 = matriz_prod(pesos[0], matriz_img); 
        matriz_soma(matriz_z2, pesos[1]);                      
        sigmoid(matriz_z2);                                    

        Matriz *matriz_z3 = matriz_prod(pesos[2], matriz_z2); 
        matriz_soma(matriz_z3, pesos[3]);                     
        sigmoid(matriz_z3);                                   

        int indice = argmax(matriz_z3);
        int digito = indice + 1;

        if(digito == valor)
            acertos ++;

        if(indice >= 0)
            confusao[valor - 1][indice]++;

        matriz_liberar(matriz_img); 
        matriz_liberar(matriz_z2); 
        matriz_liberar(matriz_z3);
    }
    //.........................................................................................//
    for(int i = 0; i < 4; i++)
            matriz_liberar(pesos[i]);

    free(pesos);
    fclose(peso); 
    fclose(lista);

    if(falhas > 0)
        printf("%d imagem(ns) com erro ficaram de fora da conta\n", falhas);

    if(total > 0)
        printf("Acurácia: %.2f%%\n", (double)acertos/total * 100);
    else
        printf("Nenhuma imagem foi processada\n");

    //.........................................................................................//
    //parte que mexe com a matriz confusão.....................................................//
    printf("\nMatriz de confusao (linha = digito real, coluna = digito previsto)\n");
    printf("     ");
    for(int i = 0; i < 10; i++)
        printf("%5d", i); //print os valores de acuracia
    printf("  acuracia\n");
 
    int maior = 0, maior_real = 0, maior_prev = 0;
    for(int d = 0; d < 10; d++)
    {
        int i = (d + 9) % 10;   // posição do dígito d na tabela (o 0 é a classe 10, posição 9)
        int soma = 0;
 
        printf("%4d ", d); 
        for(int p = 0; p < 10; p++)
        {
            int j = (p + 9) % 10;
            printf("%5d", confusao[i][j]);
            soma += confusao[i][j];
 
            if(i != j && confusao[i][j] > maior)
            {
                maior = confusao[i][j];
                maior_real = d;
                maior_prev = p;
            }
        }
        if(soma > 0)
            printf(" %6.2f%%", 100.0*confusao[i][i]/soma);
        printf("\n");
    }
 
    if(maior > 0)
        printf("\nErro mais comum: o digito %d foi previsto como %d (%d vezes)\n", maior_real, maior_prev, maior);
}