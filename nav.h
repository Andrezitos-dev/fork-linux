#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

//Função 01: nav organizar
void organizar(void);

//Função 02: nav fantasma
void fantasma(void);

//Função 03: nav conflito
void conflito(void);
void mostrar_historico_conflito(void);

//Função 04: nav esquecido
void esquecido(int limite_dias);
