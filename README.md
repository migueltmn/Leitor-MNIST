//================================= Leitor MNIST V4 ==================================//

Projeto universitário para a matéria de Algoritmos.\
O projeto é um leitor de digitos manuscritos da base MNIST, com todas as imagens sendo\
arquivos PGM na forma P5.\
O trabalho consistiu de produzir uma biblioteca de funções para se trabalhar com\
matrizes e alocar os dados contido nos arquivos em matrizes, e então realizar\
toda aplicação matemática do feedforward para obter o resultado esperado.\

! -> MODO DE USO <- !.................................................................//

O compilador utilizado foi o GCC (Gnu C Compiler) o codigo foi compilado em C99.\
Todo o projeto foi escrito e testado em um computador com ambiente linux, o comando\
para compilação foi:\

 gcc -Wall -Wextra -std=c99 main.c matriz.c -o programa -lm\

Para usar:\

./programa dados/imagens/img_[numero da imagem, de 0000 à 4999].pgm\
./programa --avaliar\

//================================ Logs da versão 1 =================================//

-> adicionado o tipo struct Matrix\
-> adicionada a função imageinfo\
-> adicionada a função matrixcreate\
-> adicionada a função matrixdisplay\
-> adicionada a função matrixfree\
-> adicionada a função matrixsum\

Arquivos PGM já estavam sendo lidos e armazenados corretamente\

//================================ Logs da versão 2 =================================//

-> Adicionada a função matrixprod\
-> Adicionada a função norma\
-> Adicionada a função sigmoid\
-> Adicionada a função argmax\
-> dado "int max" adicionado a struct Matrix\

//================================ Logs da versão 3 =================================//

-> Adicionada a função pula\
-> Adicionada a função matrixpeso\
-> matrixpeso é reescrita para melhorar a leitura e estrutura do código\
-> As funções tiveram o nome alterado para:\

imageinfo     -> imagem\
matrixcreate  -> matriz_criar\
matrixdisplay -> matriz_display\
matrixfree    -> matriz_liberar\
matrixsum     -> matriz_soma\
matrixprod    -> matriz_prod\
norma         -> matriz_norma\
sigmoid não sofreu alteração\

-> dado "int max" removido da struct Matrix\
-> typedef Matrix foi alterado para typedef Matriz\

A versão 3 já é utilizável e imprime o resultado correto, faltando apenas verificações\
de segurança em relação a memória e algumas funções;\

//================================ Logs da versão 4 =================================//

-> matriz_argmax foi alterado para apenas argmax\
-> Correções em matriz_soma\
-> Correções em matriz_peso\
-> Correções em matriz_prod\

-> mensagens de erro implementadas em stderr como especificado no trabalho\
-> malloc substituido em matriz_peso por calloc\

-> medidas de segurança implementas em:\
imagem\
matriz_criar\
matriz_peso\
matriz_prod\
matriz_soma\
matriz_norma\
matriz_display\
sigmoid\

-> Adicionada a função prever\
-> adicionado argv[] como parametro do main para que se escolha a imagem que quiser\
-> adicionado a opção --avaliar para obter a acurácia\
-> adicionada a matriz de confusão\
