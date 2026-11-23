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

###

###

###


---

## Compilação e instalação

Compile o projeto com `gcc`:

```bash
gcc -Wall -Wextra -std=c11 nav.c -o nav ou gcc nav.c -o nav && ./nav