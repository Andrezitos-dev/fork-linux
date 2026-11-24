#include <dirent.h>
#include <stdio.h>
#include "nav.h"
#include <string.h>


//nav organizar: olha a pasta atual com opendir/readdir e aponta e verifica se esta bagunçado e ordena por ordem do tipo do arquivo na hora — por exemplo, lista só arquivos que não têm extensão (sem . no nome) ou que estão soltos com nomes tipo .py, .txt. Bem direto com strchr() e strstr().

void organizar(void){
    DIR *diretorio;
    struct dirent *arquivo;
    struct stat info;

    struct {
        char nome[256];
        char extensao[256];
    } arquivos[1000], aux;

    int total = 0, baguncados = 0;
    char *extensao;

    //Abre a pasta
    diretorio = opendir(".");

    if(diretorio != NULL){
        while((arquivo = readdir(diretorio)) != NULL){

            //Ignora os arquivos ocultos e as pastas
            if(arquivo->d_name[0] == '.'){
                continue;
            }

            if(stat(arquivo->d_name, &info) != 0){
                printf("Nao foi possivel analisar: %s\n", arquivo->d_name);
                continue;
            }

            if(!S_ISREG(info.st_mode)){
                continue;
            }

            if(total == 1000){
                printf("Limite de 1000 arquivos atingido. Analise parcial.\n");
                break;
            }

            if(strlen(arquivo->d_name) >= sizeof(arquivos[total].nome)){
                printf("Nome muito longo: %s\n", arquivo->d_name);
                continue;
            }

            strcpy(arquivos[total].nome, arquivo->d_name);

            extensao = strrchr(arquivo->d_name, '.');

            //Verifica a extensao do arquivo
            if(extensao == NULL || extensao[1] == '\0'){
                strcpy(arquivos[total].extensao, "Sem extensao");
                baguncados++;
            }else{
                strcpy(arquivos[total].extensao, extensao);

                if(strcmp(extensao, ".py") == 0 || strcmp(extensao, ".txt") == 0){
                    baguncados++;
                }
            }

            total++;
        }

        closedir(diretorio);

        //Ordena os arquivos pela extensao
        for(int i = 0; i < total - 1; i++){
            for(int j = i + 1; j < total; j++){
                if(strcmp(arquivos[i].extensao, arquivos[j].extensao) > 0){
                    aux = arquivos[i];
                    arquivos[i] = arquivos[j];
                    arquivos[j] = aux;
                }
            }
        }

        if(total == 0){
            printf("Nenhum arquivo analisado.\n");
        }else{

            //Mostra os arquivos agrupados pela extensao
            for(int i = 0; i < total; i++){
                if(i == 0 || strcmp(arquivos[i].extensao, arquivos[i-1].extensao) != 0){
                    printf("\n%s:\n", arquivos[i].extensao);
                }

                printf("%s\n", arquivos[i].nome);
            }

            printf("\nTotal de arquivos analisados: %d\n", total);

            if(baguncados > 0){
                printf("Possiveis sinais de desorganizacao: %d arquivo(s).\n", baguncados);
            }else{
                printf("Nenhum sinal de desorganizacao encontrado.\n");
            }
        }
    }else{
        printf("Nao foi possivel abrir o diretorio.\n");
    }
}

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
