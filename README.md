# fork-linux
fork-linux é um utilitário de linha de comando desenvolvido em C para Linux com foco na criação, no controle e na observação de processos filhos (fork()) diretamente pelo terminal. Utilizando argc e argv para interpretar argumentos e chamadas de sistema POSIX (como fork(), execvp(), waitpid() e <unistd.h>), o programa permite executar comandos ou rotinas em processos separados, acompanhar status de saída (exit code e PIDs) e experimentar conceitos de multitarefa e isolamento de processos na prática, podendo ser compilado com gcc e disponibilizado no PATH ou via alias no shell.

## Idealizadores: André Luis, Davi Mota, Alexandre Mesquita, Caio Battist

## `nav` — Utilitário de Navegação e Inspeção em C para Linux

`nav` é um binário executável escrito em **C** para **Linux**, projetado para auxiliar na navegação e na inspeção rápida de diretórios direto pelo terminal. Ele utiliza `argc` e `argv` para interpretar comandos e se apoia em chamadas de sistema e bibliotecas padrão do POSIX/C, como `<dirent.h>` e `<sys/stat.h>`.

Compilado com `gcc` e adicionado ao `PATH` (ou chamado via *alias*/função no shell), o `nav` pode ser executado de qualquer pasta como um comando próprio.

-organização da pasta 

fork-linux/
├── main.c
├── funcoes.c
└── nav.h

---

## Funções

### - nav -o
Inspeciona o diretório atual utilizando opendir() e readdir() para avaliar se a pasta apresenta sinais de desorganização (como arquivos sem extensão ou arquivos soltos de determinados tipos, como .py e .txt) e exibe os itens agrupados/ordenados por tipo ou extensão na saída do terminal, utilizando manipulação de strings como strchr() e strstr().

### - nav -f
Varre o diretório atual e exibe exclusivamente os arquivos e pastas ocultos (aqueles cujo nome começa com ., como .gitignore ou .env). Caso nenhum item oculto seja encontrado, exibe uma mensagem informando que não há arquivos ocultos no diretório.

### - nav -c

Analisa os nomes dos itens no diretório atual em busca de padrões que costumam causar problemas em scripts, comandos no terminal ou portabilidade entre sistemas de arquivos, tais como nomes com espaços, acentos ou caracteres especiais (fora do padrão ASCII simples) e arquivos com o mesmo nome diferindo apenas por letras maiúsculas e minúsculas (ex.: Nota.txt e nota.txt).

### - nav -e

Verifica os itens do diretório atual usando metadados do sistema de arquivos (stat() / <sys/stat.h>) para identificar arquivos que não são modificados ou utilizados há um longo período de tempo em relação à data atual.

---

## Compilação e instalação

Este tutorial ensina a configurar o executável `nav` para que ele possa ser utilizado em qualquer diretório do terminal.

### 1. Compilar o projeto

Entre na pasta do projeto e execute:

```bash
gcc main.c funcoes.c -o nav
```

Isso gera o executável `nav`.

### 2. Criar a pasta de comandos pessoais

Execute:

```bash
mkdir -p ~/.local/bin
```

Essa pasta armazenará os executáveis que queremos acessar pelo terminal.

### 3. Copiar o executável

Ainda dentro da pasta do projeto, execute:

```bash
cp nav ~/.local/bin/
```

Agora o executável está na pasta de comandos pessoais.

### 4. Adicionar a pasta ao PATH

Execute:

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
```

O PATH é a variável de ambiente que informa ao terminal onde procurar os comandos executáveis.

### 5. Atualizar o terminal

Execute:

```bash
source ~/.bashrc
```

Isso aplica a alteração sem precisar reiniciar o terminal.

### 6. Testar

Você pode sair da pasta do projeto e executar:

```bash
nav -f
```

Se funcionar, a instalação foi concluída!

---

**Observação:** sempre que o código for alterado e recompilado, será necessário copiar novamente o executável para `~/.local/bin/`:

```bash
gcc main.c funcoes.c -o nav
cp nav ~/.local/bin/
```

**Pronto!** Agora o NAV pode ser executado de qualquer diretório do terminal.

Vídeo: https://youtu.be/P90J6ej510o?is=xq05IHMjk7hXWeYh