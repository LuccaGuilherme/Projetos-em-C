#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_COMPONENTES 20
#define CHAVE_BUSCA "Chip Central"

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

void lerComponentes(Componente componentes[], int* numComponentes);
void mostrarComponentes(Componente componentes[], int numComponentes);
int buscaBinariaPorNome(Componente componentes[], int numComponentes, const char* chave);

long bubbleSortNome(Componente componentes[], int numComponentes);
long insertionSortTipo(Componente componentes[], int numComponentes);
long selectionSortPrioridade(Componente componentes[], int numComponentes);

void lerComponentes(Componente componentes[], int* numComponentes) {
    int i = 0;
    char buffer[100];

    printf("\n--- Cadastro de Componentes (Max: %d) ---\n", MAX_COMPONENTES);
    printf("Digite os dados do componente (ou 'fim' para terminar):\n");

    while (i < MAX_COMPONENTES) {
        printf("\nComponente #%d\n", i + 1);

        printf("Nome do Componente (ex: Chip Central): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = 0;

        if (strcmp(buffer, "fim") == 0) break;
        if (strlen(buffer) == 0) continue;
        strcpy(componentes[i].nome, buffer);

        printf("Tipo (ex: Controle, Suporte, Propulsao): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) break;
        buffer[strcspn(buffer, "\n")] = 0;
        strcpy(componentes[i].tipo, buffer);
        
        printf("Prioridade (1 a 10): ");
        if (scanf("%d", &componentes[i].prioridade) != 1) {
            printf("Prioridade invalida. Tente novamente.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); 

        i++;
    }
    *numComponentes = i;
    printf("\n%d componentes cadastrados com sucesso.\n", *numComponentes);
}

void mostrarComponentes(Componente componentes[], int numComponentes) {
    int i; // CORREÇÃO: Declaração de i
    if (numComponentes == 0) {
        printf("\n[Lista Vazia] Nenhum componente para exibir.\n");
        return;
    }
    printf("\n--- Lista de Componentes da Torre (%d itens) ---\n", numComponentes);
    printf(" | %-28s | %-18s | %-10s |\n", "NOME", "TIPO", "PRIORIDADE");
    printf(" |------------------------------|--------------------|------------|\n");
    for (i = 0; i < numComponentes; i++) {
        printf(" | %-28s | %-18s | %-10d |\n", 
               componentes[i].nome, 
               componentes[i].tipo, 
               componentes[i].prioridade);
    }
    printf("------------------------------------------------------------------\n");
}

long bubbleSortNome(Componente componentes[], int numComponentes) {
    long comparacoes = 0;
    Componente temp;
    int i, j; // CORREÇÃO: Declaração de i e j

    for (i = 0; i < numComponentes - 1; i++) {
        for (j = 0; j < numComponentes - 1 - i; j++) {
            comparacoes++;
            if (strcmp(componentes[j].nome, componentes[j + 1].nome) > 0) {
                temp = componentes[j];
                componentes[j] = componentes[j + 1];
                componentes[j + 1] = temp;
            }
        }
    }
    return comparacoes;
}

long insertionSortTipo(Componente componentes[], int numComponentes) {
    long comparacoes = 0;
    int i, j; // CORREÇÃO: Declaração de i e j
    Componente chave;

    for (i = 1; i < numComponentes; i++) {
        chave = componentes[i];
        j = i - 1;

        while (j >= 0) {
            comparacoes++;
            if (strcmp(componentes[j].tipo, chave.tipo) > 0) {
                componentes[j + 1] = componentes[j];
                j = j - 1;
            } else {
                break;
            }
        }
        componentes[j + 1] = chave;
    }
    return comparacoes;
}

long selectionSortPrioridade(Componente componentes[], int numComponentes) {
    long comparacoes = 0;
    int i, j, indiceMin; // CORREÇÃO: Declaração de i, j e indiceMin
    Componente temp;

    for (i = 0; i < numComponentes - 1; i++) {
        indiceMin = i;
        for (j = i + 1; j < numComponentes; j++) {
            comparacoes++;
            if (componentes[j].prioridade < componentes[indiceMin].prioridade) {
                indiceMin = j;
            }
        }
        if (indiceMin != i) {
            temp = componentes[i];
            componentes[i] = componentes[indiceMin];
            componentes[indiceMin] = temp;
        }
    }
    return comparacoes;
}

int buscaBinariaPorNome(Componente componentes[], int numComponentes, const char* chave) {
    int esquerda = 0;
    int direita = numComponentes - 1;
    int comparacaoStr;
    
    printf("\n--- Iniciando Busca Binaria por '%s' ---\n", chave);

    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        comparacaoStr = strcmp(componentes[meio].nome, chave);

        if (comparacaoStr == 0) {
            return meio;
        } else if (comparacaoStr < 0) {
            esquerda = meio + 1;
        } else {
            direita = meio - 1;
        }
    }
    return -1;
}

int main() {
    Componente componentes[MAX_COMPONENTES];
    Componente copia[MAX_COMPONENTES];
    int numComponentes = 0;
    int opcao;
    long comparacoes;
    clock_t inicio, fim;
    double tempo_execucao;

    lerComponentes(componentes, &numComponentes);
    if (numComponentes == 0) {
        printf("\nNenhum componente cadastrado. Encerrando programa.\n");
        return 0;
    }

    do {
        printf("\n======================================================\n");
        printf("              MENU DE ESTRATÉGIA DE FUGA             \n");
        printf("======================================================\n");
        printf("1. Ordenar por NOME (Bubble Sort) e Buscar Chave\n");
        printf("2. Ordenar por TIPO (Insertion Sort)\n");
        printf("3. Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("4. Mostrar Lista Atual de Componentes\n");
        printf("0. Sair e Montar a Torre\n");
        printf("Escolha sua opcao: ");
        scanf("%d", &opcao);
        while (getchar() != '\n'); 

        memcpy(copia, componentes, numComponentes * sizeof(Componente));

        switch (opcao) {
            case 1:
                printf("\n>>> ESTRATÉGIA: ORDENAR POR NOME (Bubble Sort) <<<\n");
                
                inicio = clock();
                comparacoes = bubbleSortNome(copia, numComponentes);
                fim = clock();
                
                tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;
                
                printf("\n--- Desempenho do Bubble Sort ---\n");
                printf("Comparações realizadas: %ld\n", comparacoes);
                printf("Tempo de execução: %.6f segundos\n", tempo_execucao);
                mostrarComponentes(copia, numComponentes);

                int indiceChave = buscaBinariaPorNome(copia, numComponentes, CHAVE_BUSCA);
                if (indiceChave != -1) {
                    printf("\nCOMPONENTE-CHAVE ENCONTRADO! (%s) - A torre pode ser ativada!\n", CHAVE_BUSCA);
                } else {
                    printf("\nATENÇÃO: Componente-chave '%s' não encontrado. Ativação da torre falhou.\n", CHAVE_BUSCA);
                }
                break;

            case 2:
                printf("\n>>> ESTRATÉGIA: ORDENAR POR TIPO (Insertion Sort) <<<\n");

                inicio = clock();
                comparacoes = insertionSortTipo(copia, numComponentes);
                fim = clock();

                tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;
                
                printf("\n--- Desempenho do Insertion Sort ---\n");
                printf("Comparações realizadas: %ld\n", comparacoes);
                printf("Tempo de execução: %.6f segundos\n", tempo_execucao);
                mostrarComponentes(copia, numComponentes);
                break;

            case 3:
                printf("\n>>> ESTRATÉGIA: ORDENAR POR PRIORIDADE (Selection Sort) <<<\n");

                inicio = clock();
                comparacoes = selectionSortPrioridade(copia, numComponentes);
                fim = clock();

                tempo_execucao = (double)(fim - inicio) / CLOCKS_PER_SEC;

                printf("\n--- Desempenho do Selection Sort ---\n");
                printf("Comparações realizadas: %ld\n", comparacoes);
                printf("Tempo de execução: %.6f segundos\n", tempo_execucao);
                mostrarComponentes(copia, numComponentes);
                break;
                
            case 4:
                mostrarComponentes(componentes, numComponentes);
                break;

            case 0:
                printf("\nFuga iniciada com a montagem final dos componentes!\n");
                break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}