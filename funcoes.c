#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#include "nav.h"

//nav conflito: detecta problemas com o nomes escritos, por exemplo nomes com espaço ou arquivos com acentos ou arquivo com o mesmo nome sendo diferenciado só por letras maiusculas e minuscula.

//Função auxiliares

//Retorna se o nome tem espaco
static int tem_espaco(const char *nome){
    return strchr(nome, ' ') != NULL;
}

//Retorna 1 se o nome tem acento ou simbolo fora do padrao simples
static int tem_caractere_especial(const char *nome){
    const unsigned char *p;

    for (p = (const unsigned char *)nome; *p != '\0'; p++)
    {
        if (*p > 127) return 1;
        if (*p == ' ') continue;
        if (!isalnum(*p) && *p != '.' && *p != '_' && *p != '-') return 1;
    }
    return 0;
}

//Retorna 1 se a e b sao iguais ignorando maiusculas/minusculas
static int igual_sem_caixa(const char *a, const char *b){
    while (*a != '\0' && *b != '\0')
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

//Copia uma string para memoria alocada
static char *copiar_nome(const char *s){
    char *c = malloc(strlen(s) + 1);
    if (c != NULL) strcpy(c, s);
    return c;
}

static void liberar_nomes(char **nomes, int qtd){
    int i;
    for (i = 0; i < qtd; i++)
    {
        free(nomes[i]);
    }
    free(nomes);
}

//MP03

//Monta o caminho ~/.nav_conflito.log. Retorna 1 se deu certo.
static int caminho_log(char *destino, int tamanho){
    const char *home = getenv("HOME");
    if (home == NULL || (int)strlen(home) + 20 >= tamanho) return 0;
    sprintf(destino, "%s/.nav_conflito.log", home);
    return 1;
}

//Grava uma linha no fim do arquivo de historico
static void salvar_historico(int itens, int problemas){
    char caminho[512];
    char pasta[512];
    char data[32];
    time_t agora;
    FILE *arq;

    if (!caminho_log(caminho, sizeof(caminho)))
    {
        fprintf(stderr, "nav: nao foi possivel localizar o HOME.\n");
        return;
    }
    if (getcwd(pasta, sizeof(pasta)) == NULL) strcpy(pasta, "?");

    agora = time(NULL);
    strftime(data, sizeof(data), "%Y-%m-%d %H:%M:%S", localtime(&agora));

    arq = fopen(caminho, "a");//"a" = acrescenta no fim 
    if (arq == NULL)
    {
        perror("nav: erro ao abrir o historico para escrita");
        return;
    }
    fprintf(arq, "%s | %s | itens=%d | problemas=%d\n", data, pasta, itens, problemas);
    fclose(arq);
}

//nav -c -h : le e mostra o historico
void mostrar_historico_conflito(void){
    char caminho[512];
    char linha[1024];
    FILE *arq;

    if (!caminho_log(caminho, sizeof(caminho)))
    {
        fprintf(stderr, "nav: Nao foi possivel localizar o Home.\n");
        return;
    }
    arq = fopen(caminho, "r");
    if (arq == NULL)
    {
        printf("Nenhum historico foi encontrado.\n");
        return;
    }
    while (fgets(linha, sizeof(linha), arq) != NULL)
    printf("%s", linha);
    fclose(arq);
}

/*nav -c */
void conflito(void){
    DIR *dir;
    struct dirent *ent;
    char **nomes = NULL;
    char **tmp;
    int qtd = 0, cap = 0;
    int i, j, problemas = 0;

    dir = opendir(".");
    if (dir == NULL)
    {
        perror("nav: erro ao abrir o diretorio");
        return;
    }

    //1) Le todos os nomes para um vetor dinamico
    while ((ent = readdir(dir)) != NULL)
    {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;

        if (qtd == cap)
        {
            cap = (cap == 0) ? 16 : cap * 2;
            tmp = realloc(nomes, cap * sizeof(char *));
            if (tmp == NULL)
            {
                fprintf(stderr, "nav: memoria insuficiente.\n");
                liberar_nomes(nomes, qtd);
                closedir(dir);
                return;
            }
            nomes = tmp;
        }
        nomes[qtd] = copiar_nome(ent->d_name);
        if (nomes[qtd] == NULL)
        {
            fprintf(stderr, "nav: memoria insuficiente.\n");
            liberar_nomes(nomes, qtd);
            closedir(dir);
            return;
        }
        qtd++;
    }
    closedir(dir);

    //2) Problemas individuais
    for (i = 0; i < qtd; i++)
    {
        if (tem_espaco(nomes[i]))
        {
            printf("[ESPACO]    \"%s\"\n", nomes[i]);
            problemas++;
        }
        if (tem_caractere_especial(nomes[i]))
        {
            printf("[ESPECIAL]  \"%s\"\n", nomes[i]);
            problemas++;
        }
    }

    //3) Pares que diferem so na caixa (j > i evita repetir o par)
    for (i = 0; i < qtd; i++)
    {
        for (j = i + 1; j < qtd; j++)
        {
            if (igual_sem_caixa(nomes[i], nomes[j]))
            {
                printf("[CAIXA]     \"%s\" e \"%s\"\n", nomes[i], nomes[j]);
                problemas++;
            }
        }
    }

    if (problemas == 0) printf("Nenhum problema de nomenclatura encontrado.\n");
    else printf("\nTotal: %d problema(s) em %d item(ns).\n", problemas, qtd);

    //4) Persistencia e limpeza
    salvar_historico(qtd, problemas);
    liberar_nomes(nomes, qtd);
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
