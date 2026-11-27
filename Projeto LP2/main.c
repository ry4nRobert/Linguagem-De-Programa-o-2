/* 1. BIBLIOTECAS E CONSTANTES */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define TAM_TITULO 100
#define TAM_AUTOR 80
#define TAM_LEITOR 60
#define TAM_OBS 500
#define MAX_EMPRESTIMOS_LIVRO 10
#define LIMITE_EMPRESTIMOS_LEITOR 3
#define CAPACIDADE_INICIAL 2
#define ARQUIVO_DADOS "biblioteca.dat"
#define ARQUIVO_RELATORIO "relatorio_biblioteca.txt"

/* 2. DEFINICAO DOS TIPOS */
typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
    int totalExemplares;
    int disponiveis;
    int quantidadeEmprestimos;
    char leitores[MAX_EMPRESTIMOS_LIVRO][TAM_LEITOR];
    char *observacoes; /* Campo textual alocado dinamicamente */
} Livro;

typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
    int totalExemplares;
    int disponiveis;
    int quantidadeEmprestimos;
    char leitores[MAX_EMPRESTIMOS_LIVRO][TAM_LEITOR];
} LivroArquivo;

typedef struct {
    Livro *livros;
    size_t quantidade;
    size_t capacidade;
} Biblioteca;

/* 3. PROTOTIPOS DAS FUNCOES */
void limparEntrada(void);
void lerTexto(const char *mensagem, char *destino, size_t tamanho);
int lerInteiro(const char *mensagem, int minimo, int maximo);
int contemTexto(const char *texto, const char *busca);
Livro *buscarPorCodigo(Biblioteca *biblioteca, int codigo);
const Livro *buscarPorCodigoConst(const Biblioteca *biblioteca, int codigo);
int expandirBiblioteca(Biblioteca *biblioteca);
void cadastrarLivro(Biblioteca *biblioteca);
void listarLivros(const Biblioteca *biblioteca);
void buscarLivroCodigo(Biblioteca *biblioteca);
void buscarLivroTexto(const Biblioteca *biblioteca);
void editarLivro(Biblioteca *biblioteca);
void removerLivro(Biblioteca *biblioteca);
void realizarEmprestimo(Biblioteca *biblioteca);
void registrarDevolucao(Biblioteca *biblioteca);
void consultarEmprestimos(const Biblioteca *biblioteca);
int quantidadeEmprestadaPeloLeitor(const Biblioteca *biblioteca,
                                   const char *leitor);
void salvarDados(const Biblioteca *biblioteca);
void carregarDados(Biblioteca *biblioteca);
void consultarArquivo(const char *nomeArquivo);
void gerarRelatorio(const Biblioteca *biblioteca);
void liberarBiblioteca(Biblioteca *biblioteca);
void exibirMenu(void);

/* 4. FUNCAO PRINCIPAL */
int main(void) {
    Biblioteca biblioteca = {NULL, 0, 0};
    int opcao;

    carregarDados(&biblioteca);

    do {
        exibirMenu();
        opcao = lerInteiro("Escolha uma opcao: ", 0, 11);
        printf("\n");

        switch (opcao) {
            case 1:
                cadastrarLivro(&biblioteca);
                break;
            case 2:
                listarLivros(&biblioteca);
                break;
            case 3:
                buscarLivroCodigo(&biblioteca);
                break;
            case 4:
                buscarLivroTexto(&biblioteca);
                break;
            case 5:
                editarLivro(&biblioteca);
                break;
            case 6:
                removerLivro(&biblioteca);
                break;
            case 7:
                realizarEmprestimo(&biblioteca);
                break;
            case 8:
                registrarDevolucao(&biblioteca);
                break;
            case 9:
                consultarEmprestimos(&biblioteca);
                break;
            case 10:
                consultarArquivo(ARQUIVO_DADOS);
                break;
            case 11:
                gerarRelatorio(&biblioteca);
                break;
            case 0:
                salvarDados(&biblioteca);
                printf("Dados salvos. Encerrando o sistema...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

        if (opcao != 0) {
            printf("\nPressione ENTER para continuar...");
            getchar();
        }
    } while (opcao != 0);

    liberarBiblioteca(&biblioteca);
    return 0;
}

/* 5. IMPLEMENTACAO DAS FUNCOES */

/* ---------- Entrada e validacao ---------- */

void limparEntrada(void) {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* Descarta o restante da linha. */
    }
}

void lerTexto(const char *mensagem, char *destino, size_t tamanho) {
    size_t comprimento;

    for (;;) {
        printf("%s", mensagem);

        if (fgets(destino, (int)tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        comprimento = strlen(destino);

        if (comprimento > 0 && destino[comprimento - 1] == '\n') {
            destino[comprimento - 1] = '\0';
        } else {
            limparEntrada();
        }

        /* Remove espacos no inicio e no final. */
        while (isspace((unsigned char)destino[0])) {
            memmove(destino, destino + 1, strlen(destino));
        }

        comprimento = strlen(destino);
        while (comprimento > 0 &&
               isspace((unsigned char)destino[comprimento - 1])) {
            destino[--comprimento] = '\0';
        }

        if (destino[0] != '\0') {
            return;
        }

        printf("O campo nao pode ficar vazio. Tente novamente.\n");
    }
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[100];
    char *fim;
    long valor;

    for (;;) {
        printf("%s", mensagem);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return minimo;
        }

        if (strchr(linha, '\n') == NULL) {
            limparEntrada();
        }

        errno = 0;
        valor = strtol(linha, &fim, 10);

        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (errno == 0 && fim != linha && *fim == '\0' &&
            valor >= minimo && valor <= maximo) {
            return (int)valor;
        }

        printf("Entrada invalida. Digite um numero entre %d e %d.\n",
               minimo, maximo);
    }
}

/* Busca parcial sem depender de funcoes fora do padrao C. */
int contemTexto(const char *texto, const char *busca) {
    size_t i, j;

    if (texto == NULL || busca == NULL || busca[0] == '\0') {
        return 0;
    }

    for (i = 0; texto[i] != '\0'; i++) {
        for (j = 0; busca[j] != '\0' &&
                    texto[i + j] != '\0' &&
                    tolower((unsigned char)texto[i + j]) ==
                    tolower((unsigned char)busca[j]); j++) {
            /* Compara caractere por caractere. */
        }

        if (busca[j] == '\0') {
            return 1;
        }
    }

    return 0;
}

/* ---------- Busca e gerenciamento de memoria ---------- */

Livro *buscarPorCodigo(Biblioteca *biblioteca, int codigo) {
    size_t i;
    Livro *p = biblioteca->livros;

    if (p == NULL) {
        return NULL;
    }

    /* Percurso usando aritmetica de ponteiros. */
    for (i = 0; i < biblioteca->quantidade; i++, p++) {
        if (p->codigo == codigo) {
            return p;
        }
    }

    return NULL;
}

const Livro *buscarPorCodigoConst(const Biblioteca *biblioteca, int codigo) {
    size_t i;

    if (biblioteca == NULL || biblioteca->livros == NULL) {
        return NULL;
    }

    for (i = 0; i < biblioteca->quantidade; i++) {
        if ((biblioteca->livros + i)->codigo == codigo) {
            return biblioteca->livros + i;
        }
    }

    return NULL;
}

int expandirBiblioteca(Biblioteca *biblioteca) {
    size_t novaCapacidade;
    Livro *temporario;

    if (biblioteca->quantidade < biblioteca->capacidade) {
        return 1;
    }

    novaCapacidade = (biblioteca->capacidade == 0)
                         ? CAPACIDADE_INICIAL
                         : biblioteca->capacidade * 2;

    /* Usa ponteiro temporario para nao perder os dados se realloc falhar. */
    temporario = realloc(biblioteca->livros,
                         novaCapacidade * sizeof(Livro));

    if (temporario == NULL) {
        printf("Erro: nao foi possivel ampliar a memoria.\n");
        return 0;
    }

    biblioteca->livros = temporario;
    biblioteca->capacidade = novaCapacidade;
    return 1;
}

/* ---------- Cadastro e listagem ---------- */

void cadastrarLivro(Biblioteca *biblioteca) {
    Livro novo;
    char observacoes[TAM_OBS];
    int codigo;

    printf("========== CADASTRO DE LIVRO ==========\n");

    codigo = lerInteiro("Codigo do livro: ", 1, 2147483647);

    if (buscarPorCodigo(biblioteca, codigo) != NULL) {
        printf("Ja existe um livro com esse codigo.\n");
        return;
    }

    novo.codigo = codigo;
    lerTexto("Titulo: ", novo.titulo, sizeof(novo.titulo));
    lerTexto("Autor: ", novo.autor, sizeof(novo.autor));
    novo.ano = lerInteiro("Ano de publicacao: ", 1, 3000);
    novo.totalExemplares = lerInteiro("Quantidade de exemplares: ", 1, 100000);
    novo.disponiveis = novo.totalExemplares;
    novo.quantidadeEmprestimos = 0;

    lerTexto("Observacoes sobre o livro: ", observacoes, sizeof(observacoes));
    novo.observacoes = malloc(strlen(observacoes) + 1);

    if (novo.observacoes == NULL) {
        printf("Erro ao alocar memoria para as observacoes.\n");
        return;
    }

    strcpy(novo.observacoes, observacoes);

    if (!expandirBiblioteca(biblioteca)) {
        free(novo.observacoes);
        return;
    }

    biblioteca->livros[biblioteca->quantidade] = novo;
    biblioteca->quantidade++;

    printf("Livro cadastrado com sucesso!\n");
}

void listarLivros(const Biblioteca *biblioteca) {
    size_t i;
    const Livro *livro;

    printf("========== ACERVO DA BIBLIOTECA ==========\n");

    if (biblioteca->quantidade == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;

        printf("\nCodigo: %d\n", livro->codigo);
        printf("Titulo: %s\n", livro->titulo);
        printf("Autor: %s\n", livro->autor);
        printf("Ano: %d\n", livro->ano);
        printf("Exemplares: %d\n", livro->totalExemplares);
        printf("Disponiveis: %d\n", livro->disponiveis);
        printf("Emprestados: %d\n", livro->quantidadeEmprestimos);
        printf("Observacoes: %s\n",
               livro->observacoes != NULL ? livro->observacoes : "");
        printf("-----------------------------------------\n");
    }
}

void buscarLivroCodigo(Biblioteca *biblioteca) {
    int codigo = lerInteiro("Informe o codigo do livro: ", 1, 2147483647);
    Livro *livro = buscarPorCodigo(biblioteca, codigo);

    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    printf("\nLivro encontrado: %s\n", livro->titulo);
    printf("Autor: %s | Ano: %d | Disponiveis: %d\n",
           livro->autor, livro->ano, livro->disponiveis);
}

void buscarLivroTexto(const Biblioteca *biblioteca) {
    char busca[TAM_TITULO];
    size_t i;
    int encontrados = 0;
    const Livro *livro;

    lerTexto("Digite parte do titulo ou nome do autor: ",
             busca, sizeof(busca));

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;

        if (contemTexto(livro->titulo, busca) ||
            contemTexto(livro->autor, busca)) {
            printf("\nCodigo: %d | %s | %s | Disponiveis: %d\n",
                   livro->codigo, livro->titulo,
                   livro->autor, livro->disponiveis);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nenhum resultado encontrado.\n");
    }
}

/* ---------- Edicao e remocao ---------- */

void editarLivro(Biblioteca *biblioteca) {
    int codigo, novoTotal, emprestados;
    char texto[TAM_OBS];
    char *novaObservacao;
    Livro *livro;

    codigo = lerInteiro("Codigo do livro que deseja editar: ",
                        1, 2147483647);
    livro = buscarPorCodigo(biblioteca, codigo);

    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    printf("Editando: %s\n", livro->titulo);
    lerTexto("Novo titulo: ", livro->titulo, sizeof(livro->titulo));
    lerTexto("Novo autor: ", livro->autor, sizeof(livro->autor));
    livro->ano = lerInteiro("Novo ano: ", 1, 3000);

    emprestados = livro->quantidadeEmprestimos;
    novoTotal = lerInteiro("Novo total de exemplares: ",
                           emprestados, 100000);
    livro->totalExemplares = novoTotal;
    livro->disponiveis = novoTotal - emprestados;

    lerTexto("Novas observacoes: ", texto, sizeof(texto));
    novaObservacao = malloc(strlen(texto) + 1);

    if (novaObservacao == NULL) {
        printf("Nao foi possivel atualizar as observacoes.\n");
        return;
    }

    strcpy(novaObservacao, texto);
    free(livro->observacoes);
    livro->observacoes = novaObservacao;

    printf("Livro atualizado com sucesso!\n");
}

void removerLivro(Biblioteca *biblioteca) {
    int codigo;
    size_t i, posicao;
    Livro *livro;

    codigo = lerInteiro("Codigo do livro que deseja remover: ",
                        1, 2147483647);
    livro = buscarPorCodigo(biblioteca, codigo);

    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    if (livro->quantidadeEmprestimos > 0) {
        printf("Nao e possivel remover: existem emprestimos ativos.\n");
        return;
    }

    posicao = (size_t)(livro - biblioteca->livros);
    free(livro->observacoes);

    /* Compacta o vetor para nao deixar posicoes vazias. */
    for (i = posicao; i + 1 < biblioteca->quantidade; i++) {
        biblioteca->livros[i] = biblioteca->livros[i + 1];
    }

    biblioteca->quantidade--;
    printf("Livro removido com sucesso.\n");
}

/* ---------- Regra de negocio: emprestimos e devolucoes ---------- */

int quantidadeEmprestadaPeloLeitor(const Biblioteca *biblioteca,
                                   const char *leitor) {
    size_t i;
    int j, total = 0;
    const Livro *livro;

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;

        for (j = 0; j < livro->quantidadeEmprestimos; j++) {
            if (strcmp(livro->leitores[j], leitor) == 0) {
                total++;
            }
        }
    }

    return total;
}

void realizarEmprestimo(Biblioteca *biblioteca) {
    int codigo, quantidadeLeitor;
    char leitor[TAM_LEITOR];
    Livro *livro;

    printf("========== REALIZAR EMPRESTIMO ==========\n");
    codigo = lerInteiro("Codigo do livro: ", 1, 2147483647);
    livro = buscarPorCodigo(biblioteca, codigo);

    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    if (livro->disponiveis <= 0) {
        printf("Nao ha exemplares disponiveis.\n");
        return;
    }

    if (livro->quantidadeEmprestimos >= MAX_EMPRESTIMOS_LIVRO) {
        printf("Limite de registros de emprestimo deste livro atingido.\n");
        return;
    }

    lerTexto("Nome completo do leitor: ", leitor, sizeof(leitor));

    quantidadeLeitor = quantidadeEmprestadaPeloLeitor(biblioteca, leitor);

    if (quantidadeLeitor >= LIMITE_EMPRESTIMOS_LEITOR) {
        printf("Este leitor ja possui %d emprestimos ativos. Limite: %d.\n",
               quantidadeLeitor, LIMITE_EMPRESTIMOS_LEITOR);
        return;
    }

    strcpy(livro->leitores[livro->quantidadeEmprestimos], leitor);
    livro->quantidadeEmprestimos++;
    livro->disponiveis--;

    printf("Emprestimo registrado para %s!\n", leitor);
}

void registrarDevolucao(Biblioteca *biblioteca) {
    int codigo, i, j;
    char leitor[TAM_LEITOR];
    Livro *livro;

    printf("========== REGISTRAR DEVOLUCAO ==========\n");
    codigo = lerInteiro("Codigo do livro: ", 1, 2147483647);
    livro = buscarPorCodigo(biblioteca, codigo);

    if (livro == NULL) {
        printf("Livro nao encontrado.\n");
        return;
    }

    if (livro->quantidadeEmprestimos == 0) {
        printf("Este livro nao possui emprestimos ativos.\n");
        return;
    }

    lerTexto("Nome do leitor que esta devolvendo: ",
             leitor, sizeof(leitor));

    for (i = 0; i < livro->quantidadeEmprestimos; i++) {
        if (strcmp(livro->leitores[i], leitor) == 0) {
            for (j = i; j + 1 < livro->quantidadeEmprestimos; j++) {
                strcpy(livro->leitores[j], livro->leitores[j + 1]);
            }

            livro->quantidadeEmprestimos--;
            livro->leitores[livro->quantidadeEmprestimos][0] = '\0';
            livro->disponiveis++;

            printf("Devolucao registrada com sucesso!\n");
            return;
        }
    }

    printf("Nao foi encontrado emprestimo desse livro para esse leitor.\n");
}

void consultarEmprestimos(const Biblioteca *biblioteca) {
    size_t i;
    int j, encontrados = 0;
    const Livro *livro;

    printf("========== EMPRESTIMOS ATIVOS ==========\n");

    for (i = 0; i < biblioteca->quantidade; i++) {
        livro = biblioteca->livros + i;

        for (j = 0; j < livro->quantidadeEmprestimos; j++) {
            printf("Livro: %s | Codigo: %d | Leitor: %s\n",
                   livro->titulo, livro->codigo, livro->leitores[j]);
            encontrados++;
        }
    }

    if (encontrados == 0) {
        printf("Nao existem emprestimos ativos.\n");
    }
}

/* ---------- Persistencia em arquivo binario ---------- */

void salvarDados(const Biblioteca *biblioteca) {
    FILE *arquivo;
    size_t i;
    unsigned int quantidade;
    unsigned int tamanhoObservacao;
    LivroArquivo registro;

    arquivo = fopen(ARQUIVO_DADOS, "wb");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para gravacao.\n");
        return;
    }

    quantidade = (unsigned int)biblioteca->quantidade;

    if (fwrite(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        printf("Erro ao gravar a quantidade de livros.\n");
        fclose(arquivo);
        return;
    }

    for (i = 0; i < biblioteca->quantidade; i++) {
        const Livro *livro = biblioteca->livros + i;

        memset(&registro, 0, sizeof(registro));
        registro.codigo = livro->codigo;
        strcpy(registro.titulo, livro->titulo);
        strcpy(registro.autor, livro->autor);
        registro.ano = livro->ano;
        registro.totalExemplares = livro->totalExemplares;
        registro.disponiveis = livro->disponiveis;
        registro.quantidadeEmprestimos = livro->quantidadeEmprestimos;
        memcpy(registro.leitores, livro->leitores, sizeof(registro.leitores));

        tamanhoObservacao = livro->observacoes != NULL
                                ? (unsigned int)strlen(livro->observacoes)
                                : 0;

        if (fwrite(&registro, sizeof(registro), 1, arquivo) != 1 ||
            fwrite(&tamanhoObservacao, sizeof(tamanhoObservacao), 1,
                   arquivo) != 1 ||
            (tamanhoObservacao > 0 &&
             fwrite(livro->observacoes, 1, tamanhoObservacao, arquivo)
                 != tamanhoObservacao)) {
            printf("Erro durante a gravacao dos livros.\n");
            fclose(arquivo);
            return;
        }
    }

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar o arquivo de dados.\n");
        return;
    }

    printf("Dados gravados em '%s'.\n", ARQUIVO_DADOS);
}

void carregarDados(Biblioteca *biblioteca) {
    FILE *arquivo;
    unsigned int quantidade, tamanhoObservacao;
    unsigned int i;
    LivroArquivo registro;
    Livro novo;

    arquivo = fopen(ARQUIVO_DADOS, "rb");

    if (arquivo == NULL) {
        printf("Arquivo de dados ainda nao existe. Iniciando biblioteca vazia.\n");
        return;
    }

    if (fread(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        printf("Arquivo vazio ou invalido. Iniciando biblioteca vazia.\n");
        fclose(arquivo);
        return;
    }

    if (quantidade > 100000) {
        printf("Quantidade de registros invalida no arquivo.\n");
        fclose(arquivo);
        return;
    }

    for (i = 0; i < quantidade; i++) {
        memset(&registro, 0, sizeof(registro));

        if (fread(&registro, sizeof(registro), 1, arquivo) != 1 ||
            fread(&tamanhoObservacao, sizeof(tamanhoObservacao), 1,
                  arquivo) != 1 ||
            tamanhoObservacao > TAM_OBS - 1) {
            printf("Erro ou registro incompleto no arquivo. Carga interrompida.\n");
            break;
        }

        if (!expandirBiblioteca(biblioteca)) {
            break;
        }

        novo.codigo = registro.codigo;
        strcpy(novo.titulo, registro.titulo);
        strcpy(novo.autor, registro.autor);
        novo.ano = registro.ano;
        novo.totalExemplares = registro.totalExemplares;
        novo.disponiveis = registro.disponiveis;
        novo.quantidadeEmprestimos = registro.quantidadeEmprestimos;
        memcpy(novo.leitores, registro.leitores, sizeof(novo.leitores));

        novo.observacoes = malloc((size_t)tamanhoObservacao + 1);

        if (novo.observacoes == NULL) {
            printf("Memoria insuficiente ao carregar observacoes.\n");
            break;
        }

        if (tamanhoObservacao > 0 &&
            fread(novo.observacoes, 1, tamanhoObservacao, arquivo)
                != tamanhoObservacao) {
            free(novo.observacoes);
            printf("Erro ao ler observacoes do arquivo.\n");
            break;
        }

        novo.observacoes[tamanhoObservacao] = '\0';
        biblioteca->livros[biblioteca->quantidade] = novo;
        biblioteca->quantidade++;
    }

    fclose(arquivo);
    printf("%zu livro(s) carregado(s) do arquivo.\n",
           biblioteca->quantidade);
}

/* ---------- Consulta direta no arquivo com fseek e ftell ---------- */

void consultarArquivo(const char *nomeArquivo) {
    FILE *arquivo;
    unsigned int quantidade, tamanhoObservacao, i;
    int codigo, encontrado = 0;
    long posicao;
    LivroArquivo registro;
    char observacao[TAM_OBS];

    arquivo = fopen(nomeArquivo, "rb");

    if (arquivo == NULL) {
        printf("Arquivo de dados ainda nao foi criado.\n");
        return;
    }

    if (fread(&quantidade, sizeof(quantidade), 1, arquivo) != 1) {
        printf("Nao foi possivel ler o arquivo.\n");
        fclose(arquivo);
        return;
    }

    codigo = lerInteiro("Codigo do livro para consultar no arquivo: ",
                        1, 2147483647);

    for (i = 0; i < quantidade; i++) {
        posicao = ftell(arquivo);

        if (posicao < 0 ||
            fseek(arquivo, posicao, SEEK_SET) != 0 ||
            fread(&registro, sizeof(registro), 1, arquivo) != 1 ||
            fread(&tamanhoObservacao, sizeof(tamanhoObservacao), 1,
                  arquivo) != 1 ||
            tamanhoObservacao > TAM_OBS - 1) {
            printf("Erro ao percorrer os registros do arquivo.\n");
            break;
        }

        if (tamanhoObservacao > 0 &&
            fread(observacao, 1, tamanhoObservacao, arquivo)
                != tamanhoObservacao) {
            printf("Erro ao ler observacoes do registro.\n");
            break;
        }
        observacao[tamanhoObservacao] = '\0';

        if (registro.codigo == codigo) {
            printf("\nRegistro encontrado diretamente no arquivo:\n");
            printf("Codigo: %d\nTitulo: %s\nAutor: %s\n",
                   registro.codigo, registro.titulo, registro.autor);
            printf("Ano: %d\nDisponiveis: %d\nObservacoes: %s\n",
                   registro.ano, registro.disponiveis, observacao);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado) {
        printf("Codigo nao encontrado no arquivo.\n");
    }

    fclose(arquivo);
}

/* ---------- Relatorio em arquivo texto ---------- */

void gerarRelatorio(const Biblioteca *biblioteca) {
    FILE *arquivo;
    size_t i;
    int totalExemplares = 0, totalDisponiveis = 0;
    int totalEmprestados = 0;

    arquivo = fopen(ARQUIVO_RELATORIO, "w");

    if (arquivo == NULL) {
        printf("Nao foi possivel criar o relatorio.\n");
        return;
    }

    fprintf(arquivo, "========== RELATORIO DA BIBLIOTECA ==========\n\n");
    fprintf(arquivo, "Quantidade de titulos cadastrados: %zu\n\n",
            biblioteca->quantidade);

    fprintf(arquivo, "%-8s | %-30s | %-20s | %-8s | %-8s\n",
            "CODIGO", "TITULO", "AUTOR", "TOTAL", "DISPON.");
    fprintf(arquivo, "----------------------------------------------------------------------------\n");

    for (i = 0; i < biblioteca->quantidade; i++) {
        const Livro *livro = biblioteca->livros + i;

        fprintf(arquivo, "%-8d | %-30.30s | %-20.20s | %-8d | %-8d\n",
                livro->codigo, livro->titulo, livro->autor,
                livro->totalExemplares, livro->disponiveis);

        totalExemplares += livro->totalExemplares;
        totalDisponiveis += livro->disponiveis;
        totalEmprestados += livro->quantidadeEmprestimos;
    }

    fprintf(arquivo, "\nTOTAL DE EXEMPLARES: %d\n", totalExemplares);
    fprintf(arquivo, "EXEMPLARES DISPONIVEIS: %d\n", totalDisponiveis);
    fprintf(arquivo, "EMPRESTIMOS ATIVOS: %d\n", totalEmprestados);

    if (fclose(arquivo) != 0) {
        printf("Erro ao fechar o relatorio.\n");
        return;
    }

    printf("Relatorio gerado em '%s'.\n", ARQUIVO_RELATORIO);
}

/* ---------- Liberacao de memoria e menu ---------- */

void liberarBiblioteca(Biblioteca *biblioteca) {
    size_t i;

    if (biblioteca == NULL) {
        return;
    }

    for (i = 0; i < biblioteca->quantidade; i++) {
        free(biblioteca->livros[i].observacoes);
    }

    free(biblioteca->livros);
    biblioteca->livros = NULL;
    biblioteca->quantidade = 0;
    biblioteca->capacidade = 0;
}

void exibirMenu(void) {
    printf("\n");
    printf("============================================\n");
    printf("       SISTEMA DE GERENCIAMENTO DE          \n");
    printf("                 BIBLIOTECA                 \n");
    printf("============================================\n");
    printf(" 1 - Cadastrar livro\n");
    printf(" 2 - Listar livros\n");
    printf(" 3 - Buscar livro por codigo\n");
    printf(" 4 - Buscar por titulo ou autor\n");
    printf(" 5 - Editar livro\n");
    printf(" 6 - Remover livro\n");
    printf(" 7 - Realizar emprestimo\n");
    printf(" 8 - Registrar devolucao\n");
    printf(" 9 - Consultar emprestimos ativos\n");
    printf("10 - Consultar registro diretamente no arquivo\n");
    printf("11 - Gerar relatorio em TXT\n");
    printf(" 0 - Salvar e sair\n");
    printf("============================================\n");
}