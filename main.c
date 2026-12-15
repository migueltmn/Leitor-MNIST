#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matriz.h"

int main(int argc, const char *argv[])
{
    if(argc < 2 || argc > 2)
    {
        printf("Informe uma imagem ou --avaliar\n");
        return 1;
    }
    if(strcmp(argv[1], "--avaliar") == 0)
    {
        prever();
    }else{
        FILE *img = fopen(argv[1], "rb");
        FILE *peso = fopen("dados/pesos.txt", "r");

        if(img == NULL || peso == NULL) //medida de segurança caso imagens não abram
        {
            printf("Erro ao abrir a imagen\n"); 
            if(img != NULL) 
                fclose(img); 
            if(peso != NULL) 
                fclose(peso);
            return 1;
        }

        Matriz *matriz_img = matriz_criar(img); // Cria a matriz para a imagem pgm
        Matriz **pesos = matriz_peso(peso);     // cria as 4 matrizes para cada W e b

        matriz_norma(matriz_img); //normaliza a matriz do pgm
        matriz_img->linha = pesos[0]->coluna; matriz_img->coluna = 1; // ajeita o formato da matriz_img para ficar
                                                                      // adequado aos calculos

        Matriz *matriz_z2 = matriz_prod(pesos[0], matriz_img); // z2 = W1 x a¹ (a é a matriz da imagem binária)
        matriz_soma(matriz_z2, pesos[1]);                      // z2 + b1
        sigmoid(matriz_z2);                                    // a² = g(z²)

        Matriz *matriz_z3 = matriz_prod(pesos[2], matriz_z2); // W2 x a²
        matriz_soma(matriz_z3, pesos[3]);                     // z2 = (W2 x a²) + b2
        sigmoid(matriz_z3);                                   // a³ = g(z³)

        int indice = argmax(matriz_z3);
        printf("Digito previsto: %d\n", (indice + 1)%10);

        matriz_liberar(matriz_img); matriz_liberar(matriz_z2); matriz_liberar(matriz_z3);
        for(int i = 0; i < 4; i++)
            matriz_liberar(pesos[i]);
        free(pesos);

        fclose(img); fclose(peso);
    }
    return 0;
}
