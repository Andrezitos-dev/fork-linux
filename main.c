#include <dirent.h>
#include <string.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include "nav.h"

int main(int argc, char *argvr[]){
    //Chamada da Função

    if(argc == 2 && strcmp(argvr[1], "-o") == 0){
        organizar(); //Função 01 -o
    }

    if(argc == 2 && strcmp(argvr[1], "-f") == 0){
        fantasma(); //Função 02 -f
    }

    return 0;
}