#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

int proximo_id = 0;

typedef struct {
    char nome;
    int id;
} Peca;

typedef struct {
    Peca pecas[MAX_FILA];
    int frente;
    int tamanho;
} FilaCircular;

typedef struct {
    Peca pecas[MAX_PILHA];
    int topo;
} Pilha;

void inicializarFila(FilaCircular *f);
void inicializarPilha(Pilha *p);
Peca gerarPeca();

int estaCheia(FilaCircular *f);
void enfileirar(FilaCircular *f, Peca p);
Peca desenfileirar(FilaCircular *f);

int estaVaziaPilha(Pilha *p);
int estaCheiaPilha(Pilha *p);
void empilhar(Pilha *p, Peca peca);
Peca desempilhar(Pilha *p);

void exibirEstado(FilaCircular *f, Pilha *p);
void exibirMenu();
void acaoJogarPeca(FilaCircular *f);
void acaoReservarPeca(FilaCircular *f, Pilha *p);
void acaoUsarPecaReservada(Pilha *p);
void acaoTrocarPecaAtual(FilaCircular *f, Pilha *p);
void acaoTrocaMultipla(FilaCircular *f, Pilha *p);


Peca gerarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L'};
    
    nova.nome = tipos[rand() % 4];
    
    nova.id = proximo_id++;
    
    return nova;
}

void inicializarFila(FilaCircular *f) {
    int i;
    f->frente = 0;
    f->tamanho = 0;
    
    for (i = 0; i < MAX_FILA; i++) {
        enfileirar(f, gerarPeca());
    }
}

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int estaCheia(FilaCircular *f) {
    return f->tamanho == MAX_FILA;
}

int estaVazia(FilaCircular *f) {
    return f->tamanho == 0;
}

void enfileirar(FilaCircular *f, Peca p) {
    if (estaCheia(f)) {
        return; 
    }
    
    int traseira = (f->frente + f->tamanho) % MAX_FILA;
    f->pecas[traseira] = p;
    f->tamanho++;
}

Peca desenfileirar(FilaCircular *f) {
    Peca pecaRemovida;
    if (estaVazia(f)) {
        pecaRemovida.nome = '-'; 
        pecaRemovida.id = -1;
        return pecaRemovida;
    }
    
    pecaRemovida = f->pecas[f->frente];
    
    f->frente = (f->frente + 1) % MAX_FILA;
    f->tamanho--;
    
    return pecaRemovida;
}


int estaVaziaPilha(Pilha *p) {
    return p->topo == -1;
}

int estaCheiaPilha(Pilha *p) {
    return p->topo == MAX_PILHA - 1;
}

void empilhar(Pilha *p, Peca peca) {
    if (estaCheiaPilha(p)) {
        printf("\n[ERRO] Pilha de reserva cheia. Nao e possivel reservar mais pecas.\n");
        return;
    }
    p->topo++;
    p->pecas[p->topo] = peca;
}

Peca desempilhar(Pilha *p) {
    Peca pecaRemovida;
    if (estaVaziaPilha(p)) {
        pecaRemovida.nome = '-';
        pecaRemovida.id = -1;
        return pecaRemovida;
    }
    
    pecaRemovida = p->pecas[p->topo];
    p->topo--;
    return pecaRemovida;
}


void exibirEstado(FilaCircular *f, Pilha *p) {
    int i, indice; 
    printf("\n===================================================================");
    printf("\nESTADO ATUAL:");
    
    printf("\nFila de Pecas (Frente -> Tras): ");
    
    if (estaVazia(f)) {
        printf("[Vazia]");
    } else {
        indice = f->frente;
        for (i = 0; i < f->tamanho; i++) {
            printf("[%c %d]", f->pecas[indice].nome, f->pecas[indice].id);
            indice = (indice + 1) % MAX_FILA;
            if (i < f->tamanho - 1) printf(" ");
        }
    }
    
    printf("\nPilha de Reserva (Topo -> Base): ");
    
    if (estaVaziaPilha(p)) {
        printf("[Vazia] (Capacidade: 0/%d)", MAX_PILHA);
    } else {
        printf("(Capacidade: %d/%d) ", p->topo + 1, MAX_PILHA);
        for (i = p->topo; i >= 0; i--) {
            printf("[%c %d]", p->pecas[i].nome, p->pecas[i].id);
            if (i > 0) printf(" ");
        }
    }
    printf("\n===================================================================\n");
}

void exibirMenu() {
    printf("\nOpcoes disponiveis:\n");
    printf("1. Jogar peça da frente da fila (Dequeue)\n");
    printf("2. Enviar peça da fila para a pilha de reserva (Reservar)\n");
    printf("3. Usar peça da pilha de reserva (Pop)\n");
    printf("4. Trocar peça da frente da fila com o topo da pilha\n");
    printf("5. Trocar os 3 primeiros da fila com as 3 peças da pilha\n");
    printf("0. Sair\n");
    printf("Opcao escolhida: ");
}

void acaoJogarPeca(FilaCircular *f) {
    if (estaVazia(f)) {
        printf("\n[AVISO] Fila vazia! Nao e possivel jogar.\n");
        return;
    }
    
    Peca pecaJogada = desenfileirar(f);
    printf("\nAcao: Peca [%c %d] jogada da fila. ", pecaJogada.nome, pecaJogada.id);
    
    Peca novaPeca = gerarPeca();
    enfileirar(f, novaPeca);
    printf("Peca [%c %d] gerada e adicionada ao final da fila.\n", novaPeca.nome, novaPeca.id);
}

void acaoReservarPeca(FilaCircular *f, Pilha *p) {
    if (estaVazia(f)) {
        printf("\n[AVISO] Fila vazia! Nao e possivel reservar.\n");
        return;
    }
    if (estaCheiaPilha(p)) {
        printf("\n[AVISO] Pilha de reserva cheia! Nao e possivel reservar.\n");
        return;
    }
    
    Peca pecaReservada = desenfileirar(f);
    
    empilhar(p, pecaReservada);
    printf("\nAcao: Peca [%c %d] movida da fila para a reserva.\n", pecaReservada.nome, pecaReservada.id);
    
    Peca novaPeca = gerarPeca();
    enfileirar(f, novaPeca);
    printf("Peca [%c %d] gerada e adicionada ao final da fila.\n", novaPeca.nome, novaPeca.id);
}

void acaoUsarPecaReservada(Pilha *p) {
    if (estaVaziaPilha(p)) {
        printf("\n[AVISO] Pilha de reserva vazia! Nao ha pecas para usar.\n");
        return;
    }
    
    Peca pecaUsada = desempilhar(p);
    printf("\nAcao: Peca reservada [%c %d] utilizada e removida da pilha.\n", pecaUsada.nome, pecaUsada.id);
}

void acaoTrocarPecaAtual(FilaCircular *f, Pilha *p) {
    if (estaVazia(f)) {
        printf("\n[AVISO] Fila vazia! Nao e possivel realizar a troca.\n");
        return;
    }
    if (estaVaziaPilha(p)) {
        printf("\n[AVISO] Pilha vazia! Nao e possivel realizar a troca.\n");
        return;
    }

    int indiceFrente = f->frente;
    Peca pecaFila = f->pecas[indiceFrente];
    
    Peca pecaPilha = p->pecas[p->topo];
    
    f->pecas[indiceFrente] = pecaPilha;
    p->pecas[p->topo] = pecaFila;
    
    printf("\nAcao: Troca realizada entre a frente da fila ([%c %d]) e o topo da pilha ([%c %d]).\n", 
           pecaFila.nome, pecaFila.id, pecaPilha.nome, pecaPilha.id);
}

void acaoTrocaMultipla(FilaCircular *f, Pilha *p) {
    const int numTroca = 3;
    int i; 
    
    if (f->tamanho < numTroca) {
        printf("\n[AVISO] Fila tem menos de %d pecas. Nao e possivel realizar a troca multipla.\n", numTroca);
        return;
    }
    if (p->topo + 1 < numTroca) {
        printf("\n[AVISO] Pilha tem menos de %d pecas. Nao e possivel realizar a troca multipla.\n", numTroca);
        return;
    }
    
    printf("\nAcao: Troca realizada entre os %d primeiros da fila e os %d da pilha.\n", numTroca, numTroca);

    for (i = 0; i < numTroca; i++) {
        int indiceFila = (f->frente + i) % MAX_FILA;
        int indicePilha = i;
        
        Peca tempFila = f->pecas[indiceFila];
        
        f->pecas[indiceFila] = p->pecas[indicePilha];
        
        p->pecas[indicePilha] = tempFila;
    }
}


int main() {
    FilaCircular fila;
    Pilha pilha;
    int opcao;
    int i;
    
    srand(time(NULL));
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    
    for(i = 0; i < MAX_PILHA; i++) {
        Peca nova = gerarPeca();
        empilhar(&pilha, nova);
    }

    do {
        exibirEstado(&fila, &pilha);
        exibirMenu();
        
        if (scanf("%d", &opcao) != 1) {
            while (getchar() != '\n');
            opcao = -1;
        } else {
            while (getchar() != '\n');
        }

        switch (opcao) {
            case 1:
                acaoJogarPeca(&fila);
                break;
            case 2:
                acaoReservarPeca(&fila, &pilha);
                break;
            case 3:
                acaoUsarPecaReservada(&pilha);
                break;
            case 4:
                acaoTrocarPecaAtual(&fila, &pilha);
                break;
            case 5:
                acaoTrocaMultipla(&fila, &pilha);
                break;
            case 0:
                printf("\nEncerrando o Gerenciador de Pecas. Missao completa!\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);

    return 0;
}