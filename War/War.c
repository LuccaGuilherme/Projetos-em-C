#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


void cadastrarTerritorios(Territorio** mapa, int numTerritorios);
void exibirTerritorios(Territorio* mapa, int numTerritorios);
void atacar(Territorio* atacante, Territorio* defensor);
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador);
void liberarMemoria(Territorio* mapa, char* missaoJogador);

void cadastrarTerritorios(Territorio** mapa, int numTerritorios) {
    int i;
    *mapa = (Territorio*)calloc(numTerritorios, sizeof(Territorio));
    if (*mapa == NULL) {
        printf("Erro na alocacao de memoria para territórios.\n");
        exit(1);
    }

    printf("\n--- Cadastro de Territorios ---\n");
    for (i = 0; i < numTerritorios; i++) {
        printf("\nTerritorio #%d:\n", i + 1);
        printf("Nome: ");
        scanf("%s", (*mapa)[i].nome);
        printf("Cor (dono): ");
        scanf("%s", (*mapa)[i].cor);
        printf("Numero de tropas: ");
        scanf("%d", &(*mapa)[i].tropas);
    }
}


void exibirTerritorios(Territorio* mapa, int numTerritorios) {
    int i;
    printf("\n--- Situacao Atual dos Territorios ---\n");
    for (i = 0; i < numTerritorios; i++) {
        printf("ID: %d | Nome: %s | Cor: %s | Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
}


void atacar(Territorio* atacante, Territorio* defensor) {
    int dadoAtacante = rand() % 6 + 1;
    int dadoDefensor = rand() % 6 + 1;

    printf("\n--- Resultado da Batalha ---\n");
    printf("O atacante %s (cor: %s) rolou %d.\n", atacante->nome, atacante->cor, dadoAtacante);
    printf("O defensor %s (cor: %s) rolou %d.\n", defensor->nome, defensor->cor, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("\nParabens! O atacante %s venceu a batalha!\n", atacante->nome);
        
        strcpy(defensor->cor, atacante->cor);
        
        int tropasTransferidas = atacante->tropas / 2;
        defensor->tropas = tropasTransferidas;
        atacante->tropas -= tropasTransferidas;
        
    } else if (dadoDefensor > dadoAtacante) {
        printf("\nO defensor %s resistiu ao ataque. O atacante perdeu 1 tropa.\n", defensor->nome);
        atacante->tropas--;
        if (atacante->tropas < 0) {
            atacante->tropas = 0;
        }
    } else {
        printf("\nEmpate! Nenhuma alteracao nos territorios.\n");
    }
}


void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    int indiceSorteado = rand() % totalMissoes;
    strcpy(destino, missoes[indiceSorteado]);
}


int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    int i;
    int territoriosConquistados = 0;
    for (i = 0; i < tamanho; i++) {
        if (strcmp(mapa[i].cor, corJogador) == 0) {
            territoriosConquistados++;
        }
    }

    if (strstr(missao, "Conquistar 3") != NULL && territoriosConquistados >= 3) {
        return 1;
    }
    
    return 0;
}


void liberarMemoria(Territorio* mapa, char* missaoJogador) {
    free(mapa);
    free(missaoJogador);
    printf("\nMemoria alocada para territórios e missão liberada com sucesso.\n");
}

int main() {
    Territorio* mapa = NULL;
    char* missaoJogador = NULL;
    int numTerritorios;
    int idAtacante, idDefensor;
    char continuar;
    char corJogador[10];
    int venceu = 0;

    srand(time(NULL)); 
    
    char* missoes[] = {
        "Conquistar 3 territorios.",
        "Ter mais de 5 tropas em 2 territorios.",
        "Ter a maior quantidade de tropas no total.",
        "Dominar um territorio com mais de 10 tropas.",
        "Ter o nome mais bonito"
    };
    int totalMissoes = sizeof(missoes) / sizeof(missoes[0]);

    printf("--- Simulacao de Batalha com Missoes ---\n");

    
    printf("Quantos territorios voce deseja cadastrar? ");
    scanf("%d", &numTerritorios);
    cadastrarTerritorios(&mapa, numTerritorios);
    
    
    missaoJogador = (char*)malloc(sizeof(char) * 100); 
    if (missaoJogador == NULL) {
        printf("Erro na alocacao de memoria para a missao.\n");
        liberarMemoria(mapa, NULL); 
        exit(1);
    }
    
    
    printf("\nSelecione sua cor para o jogo: ");
    scanf("%s", corJogador);
    atribuirMissao(missaoJogador, missoes, totalMissoes);
    printf("\nSua missao e: %s\n", missaoJogador);
    
    do {
        
        exibirTerritorios(mapa, numTerritorios);

        printf("\n--- Escolha de Territorios para Ataque ---\n");
        printf("Escolha o ID do territorio atacante: ");
        scanf("%d", &idAtacante);

        if (idAtacante < 0 || idAtacante >= numTerritorios) {
            printf("ID de atacante invalido. Tente novamente.\n");
            continue;
        }

        printf("Escolha o ID do territorio defensor: ");
        scanf("%d", &idDefensor);

        if (idDefensor < 0 || idDefensor >= numTerritorios || idAtacante == idDefensor) {
            printf("ID de defensor invalido. Tente novamente.\n");
            continue;
        }
        
        
        if (strcmp(mapa[idAtacante].cor, corJogador) != 0) {
            printf("Apenas territorios da sua cor podem atacar.\n");
            continue;
        }
        
        if (strcmp(mapa[idAtacante].cor, mapa[idDefensor].cor) == 0) {
            printf("\nNao e possivel atacar um territorio da mesma cor. Escolha territorios diferentes.\n");
            continue;
        }
        
        atacar(&mapa[idAtacante], &mapa[idDefensor]);
        
        
        venceu = verificarMissao(missaoJogador, mapa, numTerritorios, corJogador);
        if (venceu) {
            printf("\n--- VITORIA! ---\n");
            printf("Parabens! Voce cumpriu sua missao '%s' e venceu o jogo!\n", missaoJogador);
            break; 
        }

        exibirTerritorios(mapa, numTerritorios);

        printf("\nDeseja realizar outro ataque? (s/n): ");
        scanf(" %c", &continuar);

    } while (continuar == 's' || continuar == 'S');

    
    liberarMemoria(mapa, missaoJogador);

    return 0;
}