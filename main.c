#include <stdio.h>
#include "matrix.h"

int main()
{
    FILE *img = fopen("dados/imagens/img_0000.pgm", "rb");
    FILE *peso = fopen("dados/pesos.txt", "r+");

    if(img == NULL || peso == NULL)
    {
        printf("Erro ao abrir a imagen\n");
        if(img != NULL) fclose(img); if(peso != NULL) fclose(peso);
        return 1;
    }

    fclose(img); fclose(peso);
    return 0;
}
