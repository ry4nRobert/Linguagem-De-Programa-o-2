# Sistema de Gerenciamento de Biblioteca

Projeto desenvolvido em linguagem C para a AV3 de Lógica de Programação II.

## Funcionalidades

- Cadastro, listagem, busca, edição e remoção de livros.
- Busca por código e busca parcial por título ou autor.
- Controle de empréstimos e devoluções.
- Identificação do leitor responsável por cada empréstimo.
- Limite de 3 empréstimos ativos por leitor.
- Persistência dos registros em arquivo binário (`biblioteca.dat`).
- Consulta de um registro diretamente no arquivo com `fseek` e `ftell`.
- Geração de relatório textual (`relatorio_biblioteca.txt`).

## Estrutura dos dados

Cada livro possui código, título, autor, ano, quantidade total de exemplares,
quantidade disponível, empréstimos ativos e observações alocadas dinamicamente.

O vetor de livros começa com capacidade para 2 registros e dobra de tamanho
quando necessário, usando `realloc`.

## Compilação

No terminal, dentro da pasta do arquivo `main.c`, execute:

```bash
gcc -Wall -Wextra -o programa main.c
```

Para executar:

```bash
./programa
```

No Windows, caso esteja usando MinGW:

```bash
programa.exe
```

## Arquivos gerados

- `biblioteca.dat`: dados persistidos em formato binário.
- `relatorio_biblioteca.txt`: relatório em formato texto.

Mantenha esses arquivos na mesma pasta do executável para que os dados sejam
carregados corretamente.

## Regra de negócio

Um leitor pode manter até 3 empréstimos ativos simultaneamente. O sistema
identifica o leitor pelo nome informado no empréstimo. Cada livro pode ter
até 10 empréstimos ativos registrados simultaneamente. A quantidade de
exemplares disponíveis é atualizada automaticamente em empréstimos e
devoluções.

## Análise de memória

Para compilar com AddressSanitizer em ambientes compatíveis:

```bash
gcc -Wall -Wextra -fsanitize=address -g -o programa main.c
```

Execute testes de cadastro, edição, remoção, empréstimo, devolução e saída.
A evidência da análise deve ser capturada no ambiente em que o programa for
compilado e executado.
