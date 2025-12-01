#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define TAMANHO_TABELA_HASH 10
#define CHAVE_MAX 50
#define VALOR_MAX 30
#define MIN_PISTAS_PARA_ACUSACAO 2

typedef struct Sala {
    char nome[50];
    char pista[CHAVE_MAX];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

typedef struct PistaNode {
    char pista[CHAVE_MAX];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

typedef struct HashEntry {
    char chavePista[CHAVE_MAX];
    char valorSuspeito[VALOR_MAX];
    struct HashEntry *proximo;
} HashEntry;

HashEntry *tabelaHash[TAMANHO_TABELA_HASH];

PistaNode *bstPistasColetadas = NULL;

Sala *criarSala(const char *nome, const char *pista);
void montarMapa(Sala **raiz);

PistaNode *inserirPista(PistaNode *raiz, const char *pista);
void listarPistas(PistaNode *raiz);

unsigned int hash(const char *chave);
void inserirNaHash(const char *pista, const char *suspeito);
const char *encontrarSuspeito(const char *pista);
void inicializarHash();

void explorarSalas(Sala *salaAtual);
void verificarSuspeitoFinal();
void contarPistasPorSuspeito(PistaNode *raiz, const char *suspeitoAcusado, int *contador);


Sala *criarSala(const char *nome, const char *pista) {
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        perror("Erro de alocacao de memoria para a sala");
        exit(EXIT_FAILURE);
    }
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

void montarMapa(Sala **raiz) {
    *raiz = criarSala("Hall de Entrada", "Nenhuma pista aparente.");
    
    (*raiz)->esquerda = criarSala("Sala de Jantar", "Pegadas de lama frescas.");
    (*raiz)->direita = criarSala("Biblioteca", "Um bilhete assinado por 'C'.");
    
    (*raiz)->esquerda->esquerda = criarSala("Cozinha", "Faca de cozinha faltando.");
    (*raiz)->esquerda->direita = criarSala("Escritorio", "Conta de telefone para um numero desconhecido.");
    (*raiz)->direita->esquerda = criarSala("Quarto Principal", "Um relogio quebrado parado as 2:00.");
    (*raiz)->direita->direita = criarSala("Jardim de Inverno", "Cinzas de cigarro raras.");
    
    (*raiz)->esquerda->esquerda->direita = criarSala("Despensa", "Um par de luvas de couro.");
}


PistaNode *inserirPista(PistaNode *raiz, const char *pista) {
    int comparacao;
    if (raiz == NULL) {
        PistaNode *novo = (PistaNode *)malloc(sizeof(PistaNode));
        if (novo == NULL) {
             perror("Erro de alocacao de memoria para o no de pista");
             exit(EXIT_FAILURE);
        }
        strcpy(novo->pista, pista);
        novo->esquerda = novo->direita = NULL;
        return novo;
    }

    comparacao = strcmp(pista, raiz->pista);

    if (comparacao < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (comparacao > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }

    return raiz;
}

void listarPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        listarPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        listarPistas(raiz->direita);
    }
}


unsigned int hash(const char *chave) {
    unsigned long int valor = 0;
    int i = 0;
    int limite = (int)strlen(chave);

    while (valor < ULONG_MAX && i < limite) {
        valor = valor * 37 + chave[i];
        i++;
    }
    return valor % TAMANHO_TABELA_HASH;
}

void inserirNaHash(const char *pista, const char *suspeito) {
    unsigned int indice = hash(pista);
    
    HashEntry *novo = (HashEntry *)malloc(sizeof(HashEntry));
    if (novo == NULL) {
        perror("Erro de alocacao de memoria para a hash entry");
        exit(EXIT_FAILURE);
    }
    strcpy(novo->chavePista, pista);
    strcpy(novo->valorSuspeito, suspeito);
    
    novo->proximo = tabelaHash[indice];
    tabelaHash[indice] = novo;
}

void inicializarHash() {
    int i;
    for (i = 0; i < TAMANHO_TABELA_HASH; i++) {
        tabelaHash[i] = NULL;
    }

    inserirNaHash("Pegadas de lama frescas.", "Srta. Scarlett");
    inserirNaHash("Um bilhete assinado por 'C'.", "Coronel Mustard");
    inserirNaHash("Faca de cozinha faltando.", "Srta. Scarlett");
    inserirNaHash("Conta de telefone para um numero desconhecido.", "Professor Plum");
    inserirNaHash("Um relogio quebrado parado as 2:00.", "Coronel Mustard");
    inserirNaHash("Cinzas de cigarro raras.", "Sra. White");
    inserirNaHash("Um par de luvas de couro.", "Professor Plum");
    inserirNaHash("Rastros de oleo no chao.", "Coronel Mustard");
    inserirNaHash("Fio de cabelo loiro.", "Srta. Scarlett");
}

const char *encontrarSuspeito(const char *pista) {
    unsigned int indice = hash(pista);
    HashEntry *atual = tabelaHash[indice];
    
    while (atual != NULL) {
        if (strcmp(atual->chavePista, pista) == 0) {
            return atual->valorSuspeito;
        }
        atual = atual->proximo;
    }
    return "Desconhecido"; 
}


void explorarSalas(Sala *salaAtual) {
    char acao[5];
    int pC = 0;

    if (salaAtual == NULL) {
        printf("\n[AVISO] Fim do caminho, voltando...\n");
        return;
    }

    printf("\n--- Voce esta na sala: %s ---\n", salaAtual->nome);

    if (strcmp(salaAtual->pista, "Nenhuma pista aparente.") != 0) {
        printf("PISTA ENCONTRADA: \"%s\"\n", salaAtual->pista);
        printf("Deseja coletar esta pista? (s/n): ");
        if (scanf("%4s", acao) == 1 && (acao[0] == 's' || acao[0] == 'S')) {
            bstPistasColetadas = inserirPista(bstPistasColetadas, salaAtual->pista);
            printf("Pista adicionada ao seu caderno de investigacao.\n");
            pC = 1;
        }
    }

    printf("\nOpcoes de exploracao:\n");
    if (salaAtual->esquerda) {
        printf(" [e] Esquerda (%s)", salaAtual->esquerda->nome);
    }
    if (salaAtual->direita) {
        printf(" [d] Direita (%s)", salaAtual->direita->nome);
    }
    printf(" [s] Sair da mansao\n");

    printf("Escolha a direcao: ");
    if (scanf("%4s", acao) != 1) {
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');

    switch (acao[0]) {
        case 'e':
        case 'E':
            if (salaAtual->esquerda) {
                explorarSalas(salaAtual->esquerda);
            } else {
                printf("[AVISO] Caminho para a esquerda bloqueado.\n");
            }
            break;
        case 'd':
        case 'D':
            if (salaAtual->direita) {
                explorarSalas(salaAtual->direita);
            } else {
                printf("[AVISO] Caminho para a direita bloqueado.\n");
            }
            break;
        case 's':
        case 'S':
            printf("\nDeixando a mansao. Hora de fazer a acusacao!\n");
            break;
        default:
            printf("[AVISO] Opcao invalida. Tente novamente.\n");
            explorarSalas(salaAtual);
            break;
    }
}

void contarPistasPorSuspeito(PistaNode *raiz, const char *suspeitoAcusado, int *contador) {
    if (raiz != NULL) {
        const char *suspeitoDaPista = encontrarSuspeito(raiz->pista);
        if (strcmp(suspeitoDaPista, suspeitoAcusado) == 0) {
            (*contador)++;
        }

        contarPistasPorSuspeito(raiz->esquerda, suspeitoAcusado, contador);
        
        contarPistasPorSuspeito(raiz->direita, suspeitoAcusado, contador);
    }
}

void verificarSuspeitoFinal() {
    char acusacao[VALOR_MAX];
    int pistasColetadas = 0;

    printf("\n\n=============== FASE DE ACUSAÇÃO ==============\n");
    
    printf("Pistas coletadas (em ordem alfabetica):\n");
    listarPistas(bstPistasColetadas);

    printf("\nQuem e o CULPADO? (Sugestoes: Srta. Scarlett, Coronel Mustard, Professor Plum, Sra. White)\n");
    printf("Nome do Suspeito: ");
    if (scanf("%29s", acusacao) != 1) {
        printf("\n[ERRO] Leitura invalida. Tentativa de acusacao falhou.\n");
        return;
    }
    while (getchar() != '\n');

    contarPistasPorSuspeito(bstPistasColetadas, acusacao, &pistasColetadas);

    printf("\n--- RESULTADO DA INVESTIGACAO ---\n");
    printf("Acusado: %s\n", acusacao);
    printf("Pistas de suporte encontradas: %d\n", pistasColetadas);
    
    if (pistasColetadas >= MIN_PISTAS_PARA_ACUSACAO) {
        printf("\n[VITORIA!] Parabens, detetive! Ha %d pistas suficientes para sustentar a acusacao contra %s. O caso esta encerrado.\n", 
               pistasColetadas, acusacao);
    } else {
        printf("\n[FRACASSO!] Apenas %d pistas foram encontradas, o que e insuficiente para uma acusacao solida. O culpado escapou...\n", 
               pistasColetadas);
    }
    printf("===============================================\n");
}

int main() {
    Sala *mansao = NULL;
    
    srand(time(NULL));
    inicializarHash();
    montarMapa(&mansao);

    printf("====================================================\n");
    printf("         BEM-VINDO A DETECTIVE QUEST: O FINAL       \n");
    printf("====================================================\n");
    printf("Sua missao: Explorar a mansao, coletar pistas e acusar o culpado.\n");
    
    explorarSalas(mansao);

    if (bstPistasColetadas != NULL) {
        verificarSuspeitoFinal();
    } else {
        printf("\nVoce saiu da mansao sem coletar nenhuma pista. O caso nao pode ser resolvido.\n");
    }

    return 0;
}