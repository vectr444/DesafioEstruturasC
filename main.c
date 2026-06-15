// Sistema de Ranking de Jogadores
// Disciplina: Estruturas de Dados
// Aluno: Juan Carlos Simões Soares
// Data: 15/06/2026

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// limite maximo de jogadores que o sistema aceita
#define MAX_JOGADORES 20

// nome do arquivo onde os dados ficam salvos
#define ARQUIVO_DADOS "jogadores.txt"

// struct do jogador com id, nome e pontuacao
typedef struct {
    int  id;
    char nome[50];
    int  pontos;
} Jogador;

// prototipos das funcoes obrigatorias
void cadastrarJogador(Jogador jogadores[], int *quantidade);
void listarJogadores(Jogador jogadores[], int quantidade);
int  buscarPorId(Jogador jogadores[], int quantidade, int id);
void ordenarPorPontuacao(Jogador jogadores[], int quantidade);
void exibirCampeao(Jogador jogadores[], int quantidade);

// prototipos das funcoes extras que eu adicionei
int  idJaExiste(Jogador jogadores[], int quantidade, int id);
void exibirMedia(Jogador jogadores[], int quantidade);
void listarAcimaDaMedia(Jogador jogadores[], int quantidade);
void salvarEmArquivo(Jogador jogadores[], int quantidade);
void carregarDeArquivo(Jogador jogadores[], int *quantidade);
void limparBuffer(void);
void exibirCabecalho(void);
void pausar(void);

int main(void) {
    Jogador jogadores[MAX_JOGADORES];
    int quantidade = 0;
    int opcao;

    // tenta carregar dados de uma execucao anterior
    carregarDeArquivo(jogadores, &quantidade);

    do {
        exibirCabecalho();
        printf("  Jogadores cadastrados: %d / %d\n\n", quantidade, MAX_JOGADORES);
        printf("  1 - Cadastrar jogador\n");
        printf("  2 - Listar jogadores\n");
        printf("  3 - Buscar jogador por ID\n");
        printf("  4 - Ordenar ranking por pontuacao\n");
        printf("  5 - Exibir campeao\n");
        printf("  6 - Exibir media de pontuacao\n");
        printf("  7 - Listar jogadores acima da media\n");
        printf("  0 - Sair\n");
        printf("\n  Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            limparBuffer();
            opcao = -1;
        }
        limparBuffer();
        printf("\n");

        switch (opcao) {
            case 1:
                cadastrarJogador(jogadores, &quantidade);
                break;
            case 2:
                listarJogadores(jogadores, quantidade);
                break;
            case 3: {
                int id;
                printf("  Digite o ID a buscar: ");
                scanf("%d", &id);
                limparBuffer();
                int pos = buscarPorId(jogadores, quantidade, id);
                if (pos == -1) {
                    printf("\n  [!] Jogador com ID %d nao encontrado.\n", id);
                } else {
                    printf("\n  Jogador encontrado:\n");
                    printf("  +---------+---------------------------+----------+\n");
                    printf("  | %-7s | %-25s | %-8s |\n", "ID", "Nome", "Pontos");
                    printf("  +---------+---------------------------+----------+\n");
                    printf("  | %-7d | %-25s | %-8d |\n",
                           jogadores[pos].id,
                           jogadores[pos].nome,
                           jogadores[pos].pontos);
                    printf("  +---------+---------------------------+----------+\n");
                }
                pausar();
                break;
            }
            case 4:
                ordenarPorPontuacao(jogadores, quantidade);
                printf("  [OK] Jogadores ordenados por pontuacao (decrescente).\n");
                listarJogadores(jogadores, quantidade);
                break;
            case 5:
                exibirCampeao(jogadores, quantidade);
                break;
            case 6:
                exibirMedia(jogadores, quantidade);
                break;
            case 7:
                listarAcimaDaMedia(jogadores, quantidade);
                break;
            case 0:
                // salva tudo antes de fechar
                salvarEmArquivo(jogadores, quantidade);
                printf("  Dados salvos. Ate mais!\n\n");
                break;
            default:
                printf("  [!] Opcao invalida. Tente novamente.\n");
                pausar();
        }

    } while (opcao != 0);

    return 0;
}

// limpa a tela e mostra o cabecalho do programa
void exibirCabecalho(void) {
    system("cls || clear");
    printf("  ================================================\n");
    printf("       SISTEMA DE RANKING DE JOGADORES\n");
    printf("  ================================================\n\n");
}

// espera o usuario pressionar enter para continuar
void pausar(void) {
    printf("\n  Pressione Enter para continuar...");
    getchar();
}

// descarta o que sobrou no buffer depois do scanf
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// checa se um id ja foi cadastrado antes (para nao repetir)
int idJaExiste(Jogador jogadores[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].id == id) return 1;
    }
    return 0;
}

// funcao para cadastrar um novo jogador no vetor
void cadastrarJogador(Jogador jogadores[], int *quantidade) {
    if (*quantidade >= MAX_JOGADORES) {
        printf("  [!] Limite de %d jogadores atingido!\n", MAX_JOGADORES);
        pausar();
        return;
    }

    Jogador novo;

    printf("  --- Cadastro de Jogador ---\n\n");

    // repete ate o usuario digitar um id valido e que nao esteja em uso
    do {
        printf("  ID (inteiro positivo): ");
        if (scanf("%d", &novo.id) != 1 || novo.id <= 0) {
            printf("  [!] ID invalido. Digite um numero positivo.\n");
            limparBuffer();
            novo.id = 0;
            continue;
        }
        limparBuffer();
        if (idJaExiste(jogadores, *quantidade, novo.id)) {
            printf("  [!] ID %d ja cadastrado. Escolha outro.\n", novo.id);
            novo.id = 0;
        }
    } while (novo.id <= 0);

    printf("  Nome (ate 49 caracteres): ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    // fgets deixa o \n no final, entao precisa remover
    novo.nome[strcspn(novo.nome, "\n")] = '\0';
    if (strlen(novo.nome) == 0) {
        strcpy(novo.nome, "Desconhecido");
    }

    // repete ate ter uma pontuacao valida (nao negativa)
    do {
        printf("  Pontuacao (>= 0): ");
        if (scanf("%d", &novo.pontos) != 1 || novo.pontos < 0) {
            printf("  [!] Pontuacao invalida.\n");
            limparBuffer();
            novo.pontos = -1;
        } else {
            limparBuffer();
        }
    } while (novo.pontos < 0);

    jogadores[*quantidade] = novo;
    (*quantidade)++;

    printf("\n  [OK] Jogador \"%s\" cadastrado com sucesso!\n", novo.nome);
    pausar();
}

// mostra todos os jogadores em formato de tabela
void listarJogadores(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("  [!] Nenhum jogador cadastrado.\n");
        pausar();
        return;
    }

    printf("  +---------+---------------------------+----------+\n");
    printf("  | %-7s | %-25s | %-8s |\n", "ID", "Nome", "Pontos");
    printf("  +---------+---------------------------+----------+\n");

    for (int i = 0; i < quantidade; i++) {
        printf("  | %-7d | %-25s | %-8d |\n",
               jogadores[i].id,
               jogadores[i].nome,
               jogadores[i].pontos);
    }
    printf("  +---------+---------------------------+----------+\n");
    printf("  Total: %d jogador(es)\n", quantidade);
    pausar();
}

// percorre o vetor procurando o id, retorna o indice ou -1 se nao achar
int buscarPorId(Jogador jogadores[], int quantidade, int id) {
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].id == id) return i;
    }
    return -1;
}

// ordena usando selection sort por pontuacao do maior pro menor
void ordenarPorPontuacao(Jogador jogadores[], int quantidade) {
    for (int i = 0; i < quantidade - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < quantidade; j++) {
            if (jogadores[j].pontos > jogadores[maxIdx].pontos) {
                maxIdx = j;
            }
        }
        // troca de posicao se encontrou alguem com mais pontos
        if (maxIdx != i) {
            Jogador temp      = jogadores[i];
            jogadores[i]      = jogadores[maxIdx];
            jogadores[maxIdx] = temp;
        }
    }
}

// acha e mostra o jogador com a maior pontuacao
void exibirCampeao(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("  [!] Nenhum jogador cadastrado.\n");
        pausar();
        return;
    }

    int idxMax = 0;
    for (int i = 1; i < quantidade; i++) {
        if (jogadores[i].pontos > jogadores[idxMax].pontos) {
            idxMax = i;
        }
    }

    printf("  *** CAMPEAO ***\n\n");
    printf("  ID    : %d\n", jogadores[idxMax].id);
    printf("  Nome  : %s\n", jogadores[idxMax].nome);
    printf("  Pontos: %d\n", jogadores[idxMax].pontos);
    pausar();
}

// calcula a media somando todos os pontos e dividindo pela quantidade
void exibirMedia(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("  [!] Nenhum jogador cadastrado.\n");
        pausar();
        return;
    }

    double soma = 0.0;
    for (int i = 0; i < quantidade; i++) {
        soma += jogadores[i].pontos;
    }
    double media = soma / quantidade;
    printf("  Media de pontuacao: %.2f pontos\n", media);
    pausar();
}

// lista so os jogadores que estao acima da media
void listarAcimaDaMedia(Jogador jogadores[], int quantidade) {
    if (quantidade == 0) {
        printf("  [!] Nenhum jogador cadastrado.\n");
        pausar();
        return;
    }

    // primeiro calculo a media
    double soma = 0.0;
    for (int i = 0; i < quantidade; i++) soma += jogadores[i].pontos;
    double media = soma / quantidade;

    printf("  Media: %.2f pontos\n\n", media);
    printf("  Jogadores acima da media:\n");
    printf("  +---------+---------------------------+----------+\n");
    printf("  | %-7s | %-25s | %-8s |\n", "ID", "Nome", "Pontos");
    printf("  +---------+---------------------------+----------+\n");

    int encontrou = 0;
    for (int i = 0; i < quantidade; i++) {
        if (jogadores[i].pontos > media) {
            printf("  | %-7d | %-25s | %-8d |\n",
                   jogadores[i].id,
                   jogadores[i].nome,
                   jogadores[i].pontos);
            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("  | %-41s |\n", "Nenhum jogador acima da media.");
    }
    printf("  +---------+---------------------------+----------+\n");
    pausar();
}

// grava todos os jogadores no arquivo de texto
void salvarEmArquivo(Jogador jogadores[], int quantidade) {
    FILE *fp = fopen(ARQUIVO_DADOS, "w");
    if (!fp) {
        printf("  [!] Erro ao abrir arquivo para escrita.\n");
        return;
    }
    // primeira linha e a quantidade, depois um por linha separado por |
    fprintf(fp, "%d\n", quantidade);
    for (int i = 0; i < quantidade; i++) {
        fprintf(fp, "%d|%s|%d\n",
                jogadores[i].id,
                jogadores[i].nome,
                jogadores[i].pontos);
    }
    fclose(fp);
}

// le o arquivo e carrega os jogadores (se o arquivo existir)
void carregarDeArquivo(Jogador jogadores[], int *quantidade) {
    FILE *fp = fopen(ARQUIVO_DADOS, "r");
    if (!fp) return; // arquivo nao existe ainda, normal na primeira vez

    int total = 0;
    fscanf(fp, "%d\n", &total);

    // verifica se o valor lido faz sentido antes de continuar
    if (total < 0 || total > MAX_JOGADORES) {
        fclose(fp);
        return;
    }

    for (int i = 0; i < total; i++) {
        fscanf(fp, "%d|%49[^|]|%d\n",
               &jogadores[i].id,
               jogadores[i].nome,
               &jogadores[i].pontos);
    }
    *quantidade = total;
    fclose(fp);
}
