#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h> 

#include "nav.h"

//nav organizar: olha a pasta atual com opendir/readdir e aponta e verifica se esta bagunçado e ordena por ordem do tipo do arquivo na hora — por exemplo, lista só arquivos que não têm extensão (sem . no nome) ou que estão soltos com nomes tipo .py, .txt. Bem direto com strchr() e strstr().

void organizar(void){
    DIR *diretorio; //ponteiro para pasta
    struct dirent *arquivo; //ponteiro para o arquivo
    struct stat info;

    struct {
        char nome[256];
        char extensao[256];
    } arquivos[1000], aux;

    int total = 0, baguncados = 0, parcial = 0;
    char *extensao;

    //Abre a pasta
    diretorio = opendir(".");

    if(diretorio != NULL){
        while((arquivo = readdir(diretorio)) != NULL){
            //Ignora os arquivos ocultos
            if(arquivo->d_name[0] == '.'){
                continue;
            }

            //Verifica se o item e um arquivo
            if(stat(arquivo->d_name, &info) != 0){
                printf("Nao foi possivel analisar: %s\n", arquivo->d_name);
                parcial = 1;
                continue;
            }

            if(!S_ISREG(info.st_mode)){
                continue;
            }

            if(total == 1000){
                printf("Limite de 1000 arquivos atingido.\n");
                parcial = 1;
                break;
            }

            if(strlen(arquivo->d_name) >= sizeof(arquivos[total].nome)){
                printf("Nome muito longo: %s\n", arquivo->d_name);
                parcial = 1;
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

        //Ordena por extensao e pelo nome dentro de cada grupo
        for(int i = 0; i < total - 1; i++){
            for(int j = i + 1; j < total; j++){
                if(strcmp(arquivos[i].extensao, arquivos[j].extensao) > 0 ||
                   (strcmp(arquivos[i].extensao, arquivos[j].extensao) == 0 &&
                    strcmp(arquivos[i].nome, arquivos[j].nome) > 0)){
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
                printf("Nenhum sinal de desorganizacao nos arquivos analisados.\n");
            }
        }

        if(parcial == 1){
            printf("Analise parcial do diretorio.\n");
        }
    }else{
        printf("Nao foi possivel abrir o diretorio.\n");
    }
}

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
void esquecido(int limite_dias){

    // nav esquecido: detecta arquivos que não têm sido utilizados por um longo período.

    DIR *diretorio;
    struct dirent *arquivo;
    struct stat info;

    // Vetor de structs para guardar os dados de cada arquivo esquecido.
    struct {
        char nome[256];
        int dias;
        long tamanho;
    } esquecidos[1000], aux;

    int total = 0;
    int parcial = 0;
    time_t agora = time(NULL);

    // PASSO 2: abrir a pasta
    diretorio = opendir(".");

    if(diretorio != NULL){

        // PASSO 3: percorrer todos os itens da pasta
        while((arquivo = readdir(diretorio)) != NULL){

            // Ignora arquivos ocultos
            if(arquivo->d_name[0] == '.'){
                continue;
            }

            // Pega as informações do arquivo
            if(stat(arquivo->d_name, &info) != 0){
                printf("Nao foi possivel analisar: %s\n", arquivo->d_name);
                parcial = 1;
                continue;
            }

            // Verifica se é um arquivo comum
            if(!S_ISREG(info.st_mode)){
                continue;
            }

            // PASSO 4: calcular a idade do arquivo
            int dias = (agora - info.st_mtime) / 86400;

            // PASSO 5: guardar os arquivos esquecidos
            if(dias >= limite_dias){

                if(total == 1000){
                    printf("Limite de 1000 arquivos atingido.\n");
                    parcial = 1;
                    break;
                }

                if(strlen(arquivo->d_name) >= sizeof(esquecidos[total].nome)){
                    printf("Nome muito longo: %s\n", arquivo->d_name);
                    parcial = 1;
                    continue;
                }

                strcpy(esquecidos[total].nome, arquivo->d_name);
                esquecidos[total].dias = dias;
                esquecidos[total].tamanho = (long)info.st_size;

                total++;
            }
        }

        // Fecha o diretório
        closedir(diretorio);

        // PASSO 6: ordenar do mais antigo para o mais novo
        for(int i = 0; i < total - 1; i++){
            for(int j = i + 1; j < total; j++){

                if(esquecidos[i].dias < esquecidos[j].dias){

                    aux = esquecidos[i];
                    esquecidos[i] = esquecidos[j];
                    esquecidos[j] = aux;
                }
            }
        }

        // PASSO 7: mostrar o resultado
        if(total == 0){

            printf("Nenhum arquivo esquecido (sem modificacao ha %d dia(s) ou mais).\n", limite_dias);

        }else{

            printf("Arquivos sem modificacao ha %d dia(s) ou mais:\n\n", limite_dias);

            for(int i = 0; i < total; i++){
                printf("%5d dias  %10ld bytes  %s\n",
                    esquecidos[i].dias,
                    esquecidos[i].tamanho,
                    esquecidos[i].nome);
            }

            printf("\nTotal de arquivos esquecidos: %d\n", total);
        }

        if(parcial == 1){
            printf("Analise parcial do diretorio.\n");
        }

    }else{

        printf("Nao foi possivel abrir o diretorio.\n");
    }
}
