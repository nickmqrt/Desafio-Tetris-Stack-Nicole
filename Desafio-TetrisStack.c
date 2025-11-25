//Dev: Nicole
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

int idCount = 0;

// Peça do jogo
typedef struct {
    char tipo;
    int id;
} Peca;

// Fila circular
typedef struct {
    Peca pecas[TAM_FILA];
    int inicio;
    int fim;
    int qtd;
} Fila;

// Pilha normal
typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} Pilha;

// Cria peça nova
Peca criarPeca() {
    Peca nova;
    char tipos[] = {'I', 'O', 'T', 'L'};
    nova.tipo = tipos[rand() % 4];
    nova.id = idCount++;
    return nova;
}

// Funções da fila
void startFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->qtd = 0;
}

int filaVazia(Fila *f) {
    return f->qtd == 0;
}

int filaCheia(Fila *f) {
    return f->qtd == TAM_FILA;
}

void botarNaFila(Fila *f, Peca p) {
    if (filaCheia(f)) return;
    f->pecas[f->fim] = p;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->qtd++;
}

void tirarDaFila(Fila *f, Peca *p) {
    if (filaVazia(f)) return;
    *p = f->pecas[f->inicio];
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->qtd--;
}

// Funções da pilha
void startPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

void botarNaPilha(Pilha *p, Peca peca) {
    if (pilhaCheia(p)) return;
    p->topo++;
    p->pecas[p->topo] = peca;
}

void tirarDaPilha(Pilha *p, Peca *peca) {
    if (pilhaVazia(p)) return;
    *peca = p->pecas[p->topo];
    p->topo--;
}

// Mostra como tá tudo
void mostrarTudo(Fila *f, Pilha *p) {
    printf("\n=== AGORA ===\n");
    
    // Mostra fila
    printf("Fila: ");
    if (filaVazia(f)) {
        printf("[Vazia]");
    } else {
        for (int i = 0, idx = f->inicio; i < f->qtd; i++, idx = (idx + 1) % TAM_FILA) {
            printf("[%c %d] ", f->pecas[idx].tipo, f->pecas[idx].id);
        }
    }
    printf("\n");
    
    // Mostra pilha
    printf("Pilha (de cima pra baixo): ");
    if (pilhaVazia(p)) {
        printf("[Vazia]");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->pecas[i].tipo, p->pecas[i].id);
        }
    }
    printf("\n");
}

// Mostra menu
int mostrarMenu() {
    int op;
    printf("\n=== O QUE FAZER? ===\n");
    printf("1\tJogar peça da frente\n");
    printf("2\tBotar peça na reserva\n");
    printf("3\tUsar peça da reserva\n");
    printf("4\tTrocar frente da fila com topo da pilha\n");
    printf("5\tTrocar 3 primeiros de cada\n");
    printf("0\tSair\n");
    printf("Escolha: ");
    scanf("%d", &op);
    return op;
}

int main() {
    srand(time(NULL));
    Fila fila;
    Pilha pilha;
    int op;
    
    // Começa tudo
    startFila(&fila);
    startPilha(&pilha);
    
    // Enche a fila
    for (int i = 0; i < TAM_FILA; i++) {
        botarNaFila(&fila, criarPeca());
    }
    
    // Enche a pilha
    for (int i = 0; i < TAM_PILHA; i++) {
        botarNaPilha(&pilha, criarPeca());
    }
    
    printf("=== JOGO DE PEÇAS - FILA E PILHA ===\n");
    
    do {
        mostrarTudo(&fila, &pilha);
        op = mostrarMenu();
        
        switch (op) {
            case 1: // Joga peça da frente
                if (!filaVazia(&fila)) {
                    Peca sai;
                    tirarDaFila(&fila, &sai);
                    printf("Jogou peça [%c %d] da fila\n", sai.tipo, sai.id);
                    
                    // Bota peça nova se tiver espaço
                    if (!filaCheia(&fila)) {
                        botarNaFila(&fila, criarPeca());
                    }
                } else {
                    printf("Fila vazia!\n");
                }
                break;
                
            case 2: // Manda pra reserva
                if (filaVazia(&fila)) {
                    printf("Fila vazia!\n");
                } else if (pilhaCheia(&pilha)) {
                    printf("Pilha cheia!\n");
                } else {
                    Peca move;
                    tirarDaFila(&fila, &move);
                    botarNaPilha(&pilha, move);
                    printf("Mandou peça [%c %d] pra reserva\n", move.tipo, move.id);
                    
                    // Bota peça nova
                    if (!filaCheia(&fila)) {
                        botarNaFila(&fila, criarPeca());
                    }
                }
                break;
                
            case 3: // Usa peça da reserva
                if (pilhaVazia(&pilha)) {
                    printf("Pilha vazia!\n");
                } else {
                    Peca usa;
                    tirarDaPilha(&pilha, &usa);
                    printf("Usou peça da reserva [%c %d]\n", usa.tipo, usa.id);
                }
                break;
                
            case 4: // Troca frente com topo
                if (filaVazia(&fila) || pilhaVazia(&pilha)) {
                    printf("Fila ou pilha vazia!\n");
                } else {
                    // Troca simples
                    Peca temp = fila.pecas[fila.inicio];
                    fila.pecas[fila.inicio] = pilha.pecas[pilha.topo];
                    pilha.pecas[pilha.topo] = temp;
                    printf("Trocou frente da fila com topo da pilha\n");
                }
                break;
                
            case 5: // Troca 3 de cada
                if (fila.qtd < 3 || pilha.topo < 2) {
                    printf("Precisa ter 3 em cada!\n");
                } else {
                    // Troca as 3 primeiras
                    for (int i = 0; i < 3; i++) {
                        int idxFila = (fila.inicio + i) % TAM_FILA;
                        int idxPilha = pilha.topo - i;
                        
                        Peca temp = fila.pecas[idxFila];
                        fila.pecas[idxFila] = pilha.pecas[idxPilha];
                        pilha.pecas[idxPilha] = temp;
                    }
                    printf("Trocou os 3 primeiros de cada\n");
                }
                break;
                
            case 0: // Sai
                printf("Saindo...\n");
                break;
                
            default:
                printf("Opção errada!\n");
        }
        
    } while (op != 0);
    
    return 0;
}
