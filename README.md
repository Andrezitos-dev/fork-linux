# fork-linux
fork-linux é um utilitário de linha de comando desenvolvido em C para Linux com foco na criação, no controle e na observação de processos filhos (fork()) diretamente pelo terminal. Utilizando argc e argv para interpretar argumentos e chamadas de sistema POSIX (como fork(), execvp(), waitpid() e <unistd.h>), o programa permite executar comandos ou rotinas em processos separados, acompanhar status de saída (exit code e PIDs) e experimentar conceitos de multitarefa e isolamento de processos na prática, podendo ser compilado com gcc e disponibilizado no PATH ou via alias no shell.

## Idealizadores: André Luis, Davi Mota, Alexandre Mesquita, Caio Battist

## `nav` — Utilitário de Navegação e Inspeção em C para Linux

`nav` é um binário executável escrito em **C** para **Linux**, projetado para auxiliar na navegação e na inspeção rápida de diretórios direto pelo terminal. Ele utiliza `argc` e `argv` para interpretar comandos e se apoia em chamadas de sistema e bibliotecas padrão do POSIX/C, como `<dirent.h>` e `<sys/stat.h>`.

Compilado com `gcc` e adicionado ao `PATH` (ou chamado via *alias*/função no shell), o `nav` pode ser executado de qualquer pasta como um comando próprio.

fork-linux/
├── main.c
├── funcoes.c
└── nav.h

---

## Funções

### - nav organizar
nav organizar
Inspeciona o diretório atual utilizando opendir() e readdir() para avaliar se a pasta apresenta sinais de desorganização (como arquivos sem extensão ou arquivos soltos de determinados tipos, como .py e .txt) e exibe os itens agrupados/ordenados por tipo ou extensão na saída do terminal, utilizando manipulação de strings como strchr() e strstr().

### - nav fantasma
arre o diretório atual e exibe exclusivamente os arquivos e pastas ocultos (aqueles cujo nome começa com ., como .gitignore ou .env). Caso nenhum item oculto seja encontrado, exibe uma mensagem informando que não há arquivos ocultos no diretório.

### - nav conflito

Analisa os nomes dos itens no diretório atual em busca de padrões que costumam causar problemas em scripts, comandos no terminal ou portabilidade entre sistemas de arquivos, tais como nomes com espaços, acentos ou caracteres especiais (fora do padrão ASCII simples) e arquivos com o mesmo nome diferindo apenas por letras maiúsculas e minúsculas (ex.: Nota.txt e nota.txt).

### - nav esquecido

Verifica os itens do diretório atual usando metadados do sistema de arquivos (stat() / <sys/stat.h>) para identificar arquivos que não são modificados ou utilizados há um longo período de tempo em relação à data atual.

---

## Compilação e instalação

Compile o projeto com `gcc`:

```bash
gcc -Wall -Wextra -std=c11 nav.c -o nav ou gcc nav.c -o nav && ./nav