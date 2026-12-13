#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// tamanho maximo para 50000 elementos
#define tamanho 50001

typedef struct lista {
	int vetor[tamanho];
	int quant; // quantidade de elementos atuais
} Lista;

Lista l;

void inserir(int valor);  // insere no final
int remover();            // remove do final
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

void inserir(int valor) {
	if(!verificarCheia()) {
		l.vetor[l.quant] = valor;
		l.quant++;
	} else {
		printf("Nao eh possivel inserir: lista cheia");
	}
}

int remover() {
	if(!verificarVazia()) {
		l.quant--;
		return l.vetor[l.quant];
	} else {
		printf("A lista estah vazia.");
		return 0;
	}
}

void imprimir() {
	int i;
	if(!verificarVazia()) {
		for(i = 0; i < l.quant; i++) {
			printf("%d ", l.vetor[i]);
		}
	} else {
		printf("A lista estah vazia.");
	}
}

int verificarCheia() {
	if(l.quant == tamanho)
		return 1;
	else
		return 0;
}

int verificarVazia() {
	if(l.quant == 0)
		return 1;
	else
		return 0;
}

void inicializar() {
	l.quant = 0;
}

int numeroAleatorio(int low, int high) {
    double d = (double) rand() / ((double) RAND_MAX + 1);
    return low + (int)(d * (high - low + 1));
}

int obterDado() {
	return numeroAleatorio(0, tamanho - 1);
}

// evita otimizacao do compilador (conforme orientacao do trabalho)
// em testes grandes o printf deixa lento - comente se precisar
void exibirDado(int valor) {
	printf("\nElemento: %i", valor);
	// volatile int x = valor;
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
	int opcao, valor, i, quantidade;
	
	srand(time(NULL));
	
	printf("Digite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);
	
	if(quantidade >= tamanho) {
		printf("\nQuantidade maior ou igual ao tamanho maximo da lista (%d).\nAjuste e rode de novo.\n", tamanho);
		return 1;
	}
	
	inicializar();
	
	do {
		printf("\n     MENU - LISTA (memoria sequencial)");
		printf("\n1. Inserir %d elementos na lista", quantidade);	
		printf("\n2. Remover %d elementos da lista", quantidade);
		printf("\n3. Imprimir a lista");
		printf("\n4. Inicializar lista");
        printf("\n5. Sair");
		printf("\nDigite a opcao: ");
		scanf("%d", &opcao);
		
		switch(opcao) {
			case 1:
				inicializar();
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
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
            	// enche primeiro
            	for(i = 0; i < quantidade; i++) {
					valor = obterDado();
  			    	inserir(valor);
  				}
            	start = (double) clock();
            	for(i = 0; i < quantidade; i++) {
   					valor = remover();
   					exibirDado(valor);	
				}
				finish = (double) clock();
  				elapsed = finish - start;
  				printf("\nForam utilizados %.2f clocks", elapsed);
				break;
			case 3:
				inicializar();
            	for(i = 0; i < quantidade; i++) {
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
				printf("\nEncerrando o programa...");
				break;
			default:
				printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
		}
		
	} while(opcao != 5);
	
	return 0;
}
