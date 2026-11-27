#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#include "nav.h"

int main(int argc, char *argvr[]){
    //Chamada da Função
    if(argc == 2 && strcmp(argvr[1], "-o") == 0){
        organizar(); //Função 01 -o
    }
    else if(argc == 2 && strcmp(argvr[1], "-f") == 0){
        
        fantasma(); //Função 02 -f
    }
    else if(argc == 2 && strcmp(argvr[1], "-c") == 0){
        
        conflito(); //Função 03 -c
    }
    else if(argc == 3 && strcmp(argvr[1], "-c") == 0 &&strcmp(argvr[2], "-h") == 0){
        
        mostrar_historico_conflito();//Função 03 -c
    }
    else if(argc == 2 && strcmp(argvr[1], "-e") == 0){
        esquecido(30);
    }

    return 0;
}