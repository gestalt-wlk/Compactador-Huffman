#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huffman.h"


int main(int argc, char *argv[])
{

    if(argc != 4){
        fprintf(stderr, "Incorreto. Formatos aceitos: -c e -d\n");
        return EXIT_FAILURE;
    }

    if(strcmp(argv[1], "-c") == 0){
        compress(argv[2], argv[3]);
    } else {
        if(strcmp(argv[1], "-d") == 0){
            decompress(argv[2], argv[3]);
        } else {
            fprintf(stderr, "Erro: Opção Inválida.\n");
            return EXIT_FAILURE;
        }
    }
    return EXIT_SUCCESS;
}