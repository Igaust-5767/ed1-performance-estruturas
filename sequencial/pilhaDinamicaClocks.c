#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define tamanho 50001

typedef struct no {
    int num;
    struct no *prox;
} No;

typedef struct pilha {
    No *topo;
} Pilha;

Pilha p;

void inserir(int valor);
int remover();
void imprimir();
int verificarVazia();
void inicializar();
void liberar();

int verificarVazia() {
    return (p.topo == NULL);
}

void inicializar() {
    liberar();
    p.topo = NULL;
}

void liberar() {
    No *atual = p.topo;
    while (atual != NULL) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    p.topo = NULL;
}

void inserir(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        return;
    }
    novo->num = valor;
    novo->prox = p.topo;
    p.topo = novo;
}

int remover() {
    if (!verificarVazia()) {
        No *removido = p.topo;
        int valor = removido->num;
        p.topo = removido->prox;
        free(removido);
        return valor;
    } else {
        printf("A pilha estah vazia.");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        No *atual = p.topo;
        while (atual != NULL) {
            printf("%d ", atual->num);
            atual = atual->prox;
        }
    } else {
        printf("A pilha estah vazia.");
    }
}

int numeroAleatorio(int low, int high) {
    double d = (double) rand() / ((double) RAND_MAX + 1);
    return low + (int)(d * (high - low + 1));
}

int obterDado() {
    return numeroAleatorio(0, tamanho - 1);
}

/* Em coleta de dados o printf deixa a medicao dominada por I/O.
   Mantido conforme orientacao do trabalho; comente se necessario. */
void exibirDado(int valor) {
    printf("\nElemento: %i", valor);
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
    int opcao, valor, i, quantidade;

    srand(time(NULL));
    p.topo = NULL;

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    inicializar();

    do {
        printf("\n     MENU - PILHA (memoria dinamica)");
        printf("\n1. Inserir %d elementos na pilha", quantidade);
        printf("\n2. Remover %d elementos da pilha", quantidade);
        printf("\n3. Imprimir a pilha");
        printf("\n4. Inicializar pilha");
        printf("\n5. Sair");
        printf("\nDigite a opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                inicializar();
                start = (double) clock();
                for (i = 0; i < quantidade; i++) {
                    valor = obterDado();
                    inserir(valor);
                    exibirDado(valor);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;
            case 2:
                inicializar();
                for (i = 0; i < quantidade; i++) {
                    valor = obterDado();
                    inserir(valor);
                }
                start = (double) clock();
                for (i = 0; i < quantidade; i++) {
                    valor = remover();
                    exibirDado(valor);
                }
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;
            case 3:
                inicializar();
                for (i = 0; i < quantidade; i++) {
                    valor = obterDado();
                    inserir(valor);
                }
                start = (double) clock();
                imprimir();
                finish = (double) clock();
                elapsed = finish - start;
                printf("\nForam utilizados %.2f clocks", elapsed);
                break;
            case 4:
                inicializar();
                printf("\nPilha inicializada.");
                break;
            case 5:
                liberar();
                printf("\nEncerrando o programa...");
                break;
            default:
                printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
        }
    } while (opcao != 5);

    return 0;
}
