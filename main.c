#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"

int main()
{
    FILE *img = fopen("dados/imagens/img_2205.pgm", "rb");
    FILE *peso = fopen("dados/pesos.txt", "r");

    if(img == NULL || peso == NULL)
    {
        printf("Erro ao abrir a imagen\n");
        if(img != NULL) fclose(img); if(peso != NULL) fclose(peso);
        return 1;
    }

    Matriz *x = matriz_criar(img);
    Matriz **pesos = matriz_peso(peso);

    matriz_norma(x);
    x->linha = pesos[0]->coluna; x->coluna = 1;

    Matriz *a1 = matriz_prod(pesos[0], x);
    matriz_soma(a1, pesos[1]);
    sigmoid(a1);

    Matriz *a2 = matriz_prod(pesos[2], a1);       
    matriz_soma(a2, pesos[3]);
    sigmoid(a2);
 
    // matriz_display(a2);                        
    int indice = matriz_argmax(a2);
    printf("Digito previsto: %d\n", (indice + 1) % 10);   
 
    matriz_liberar(x); matriz_liberar(a1); matriz_liberar(a2);
    for(int i = 0; i < 4; i++)
        matriz_liberar(pesos[i]);
    free(pesos);

    fclose(img); fclose(peso);
    return 0;
}
