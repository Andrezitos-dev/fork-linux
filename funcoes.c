#include <dirent.h>
#include <stdio.h>
#include "nav.h"



//nav organizar: olha a pasta atual com opendir/readdir e aponta e verifica se esta bagunçado e ordena por ordem do tipo do arquivo na hora — por exemplo, lista só arquivos que não têm extensão (sem . no nome) ou que estão soltos com nomes tipo .py, .txt. Bem direto com strchr() e strstr().

//nav fantasma: olha na pasta atual e imprime só os arquivos ocultos, caso não tenha, imprimira a mensagem.
void fantasma(void){
    DIR *diretorio; //ponteiro para pasta
    struct dirent *arquivo; //ponteiro para o arquivo

    //Abre a pasta
    diretorio = opendir(".");
    
    if(diretorio != NULL){
        int achou = 0;
        while((arquivo = readdir(diretorio)) != NULL){
            if(arquivo->d_name[0] == '.' && arquivo->d_name[1] !='\0' && !(arquivo->d_name[1] == '.' && arquivo->d_name[2] == '\0')){
                printf("%s\n", arquivo->d_name);
                achou = 1;
            }
        }
        if(achou == 0){
            printf("Arquivos ocultos inexistentes.\n");
        }
        
        closedir(diretorio);
    }

}

//nav conflito: detecta problemas com o nomes escritos, por exemplo nomes com espaço ou arquivos com acentos ou arquivo com o mesmo nome sendo diferenciado só por letras maiusculas e minuscula.

//nav esquecido: detecta arquivos que não tem sido utilizado por um longo périodo de tempo.
