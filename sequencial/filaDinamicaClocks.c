#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define tamanho 50001

typedef struct no {
    int num;
    struct no *prox;
} No;

typedef struct fila {
    No *inicio;
    No *fim;
} Fila;

Fila f;

void inserir(int valor);
int remover();
void imprimir();
int verificarVazia();
void inicializar();
void liberar();

int verificarVazia() {
    return (f.inicio == NULL);
}

void inicializar() {
    liberar();
    f.inicio = NULL;
    f.fim = NULL;
}

void liberar() {
    No *atual = f.inicio;
    while (atual != NULL) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    f.inicio = NULL;
    f.fim = NULL;
}

void inserir(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        return;
    }
    novo->num = valor;
    novo->prox = NULL;
    if (verificarVazia()) {
        f.inicio = novo;
        f.fim = novo;
    } else {
        f.fim->prox = novo;
        f.fim = novo;
    }
}

int remover() {
    if (!verificarVazia()) {
        No *removido = f.inicio;
        int valor = removido->num;
        f.inicio = removido->prox;
        if (f.inicio == NULL) {
            f.fim = NULL;
        }
        free(removido);
        return valor;
    } else {
        printf("A fila estah vazia.");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        No *atual = f.inicio;
        while (atual != NULL) {
            printf("%d ", atual->num);
            atual = atual->prox;
        }
    } else {
        printf("A fila estah vazia.");
    }
}

int numeroAleatorio(int low, int high) {
    double d = (double) rand() / ((double) RAND_MAX + 1);
    return low + (int)(d * (high - low + 1));
}

int obterDado() {
    return numeroAleatorio(0, tamanho - 1);
}

void exibirDado(int valor) {
    printf("\nElemento: %i", valor);
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
    int opcao, valor, i, quantidade;

    srand(time(NULL));
    f.inicio = NULL;
    f.fim = NULL;

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    inicializar();

    do {
        printf("\n     MENU - FILA SIMPLES (memoria dinamica)");
        printf("\n1. Inserir %d elementos na fila", quantidade);
        printf("\n2. Remover %d elementos da fila", quantidade);
        printf("\n3. Imprimir a fila");
        printf("\n4. Inicializar fila");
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
                printf("\nFila inicializada.");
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
