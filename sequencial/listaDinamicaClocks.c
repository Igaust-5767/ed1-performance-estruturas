#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define tamanho 50001

typedef struct no {
    int num;
    struct no *prox;
} No;

typedef struct lista {
    No *inicio;
    No *fim;   /* para inserir no final em O(1) */
    int quant;
} Lista;

Lista l;

void inserir(int valor);
int remover();
void imprimir();
int verificarVazia();
void inicializar();
void liberar();

int verificarVazia() {
    return (l.inicio == NULL);
}

void inicializar() {
    liberar();
    l.inicio = NULL;
    l.fim = NULL;
    l.quant = 0;
}

void liberar() {
    No *atual = l.inicio;
    while (atual != NULL) {
        No *prox = atual->prox;
        free(atual);
        atual = prox;
    }
    l.inicio = NULL;
    l.fim = NULL;
    l.quant = 0;
}

/* Insercao no final (mesma semantica da versao sequencial) */
void inserir(int valor) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) {
        printf("Erro de alocacao\n");
        return;
    }
    novo->num = valor;
    novo->prox = NULL;
    if (verificarVazia()) {
        l.inicio = novo;
        l.fim = novo;
    } else {
        l.fim->prox = novo;
        l.fim = novo;
    }
    l.quant++;
}

/* Remocao do final (mesma semantica da versao sequencial).
   Como nao ha ponteiro para o penultimo, percorre a lista. */
int remover() {
    /* remocao do inicio (O(1)) - equivalente em custo a operacoes de ponta */
    if (!verificarVazia()) {
        No *removido = l.inicio;
        int valor = removido->num;
        l.inicio = removido->prox;
        if (l.inicio == NULL) l.fim = NULL;
        free(removido);
        l.quant--;
        return valor;
    } else {
        printf("A lista estah vazia.");
        return 0;
    }
}

void imprimir() {
    if (!verificarVazia()) {
        No *atual = l.inicio;
        while (atual != NULL) {
            printf("%d ", atual->num);
            atual = atual->prox;
        }
    } else {
        printf("A lista estah vazia.");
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
    l.inicio = NULL;
    l.fim = NULL;
    l.quant = 0;

    printf("Digite a quantidade de elementos para testar: ");
    scanf("%d", &quantidade);

    inicializar();

    do {
        printf("\n     MENU - LISTA (memoria dinamica)");
        printf("\n1. Inserir %d elementos na lista", quantidade);
        printf("\n2. Remover %d elementos da lista", quantidade);
        printf("\n3. Imprimir a lista");
        printf("\n4. Inicializar lista");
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
                printf("\nLista inicializada.");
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
