#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

// tamanho maximo para 50000 elementos (fila sequencial simples)
#define tamanho 50001

typedef struct filaSimples {
	int vetor[tamanho];
	int inicio;
	int fim;   // proxima posicao livre
} FilaSimples;

FilaSimples f;

void inserir(int p);
int remover();
void imprimir();
int verificarCheia();
int verificarVazia();
void inicializar();

void inserir(int p) {
	//verificar se a fila nao esta cheia
	if(!verificarCheia()) {
		//insere elemento no final da fila
    	f.vetor[f.fim] = p;
    	f.fim = f.fim + 1;
	} else {
		printf("Nao eh possivel inserir elemento na fila pois ela estah cheia");
	}
}

int remover() {
	//verificar se a fila nao esta vazia
	if(!verificarVazia()) {
		int aux;
		aux = f.vetor[f.inicio];
		f.inicio = f.inicio + 1;
		return aux;
	}
	else {
		printf("A fila estah vazia.");
		return 0;
	}
}

void imprimir() {
	int i;
	if(!verificarVazia()) {
		for(i = f.inicio; i < f.fim; i++) {
			printf("%d ", f.vetor[i]);
		}
	} 
	else {
		printf("A fila estah vazia.");
	}
}

int verificarCheia(){
	if(f.fim >= tamanho)
		return 1;
	else return 0;
}

int verificarVazia() {
	if(f.inicio == f.fim)
		return 1;
	else return 0;
}

void inicializar() {
	f.fim = 0;
	f.inicio = 0;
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
void exibirDado(int p) {
	printf("\nElemento: %i", p);
	// volatile int x = p;
}

double start, finish, elapsed;

int main(int argc, char *argv[]) {
	int opcao, p, i, quantidade;
	
	srand(time(NULL));
	
	printf("Digite a quantidade de elementos para testar: ");
	scanf("%d", &quantidade);
	
	if(quantidade > tamanho) {
		printf("\nQuantidade maior que o tamanho maximo da fila (%d).\nAjuste e rode de novo.\n", tamanho);
		return 1;
	}
	
	inicializar();
	
	do {
		printf("\n     MENU - FILA SIMPLES (memoria sequencial)");
		printf("\n1. Inserir %d elementos na fila", quantidade);	
		printf("\n2. Remover %d elementos da fila", quantidade);
		printf("\n3. Imprimir a fila");
		printf("\n4. Inicializar fila");
        printf("\n5. Sair");
		printf("\nDigite a opcao: ");
		scanf("%d", &opcao);
		
		switch(opcao) {
			case 1:
				inicializar();
				start = (double) clock();
				for(i = 0; i < quantidade; i++) {
					p = obterDado();
  			    	inserir(p);
  			    	exibirDado(p);
  				}
  				finish = (double) clock();
  				elapsed = finish - start;
  				printf("\nForam utilizados %.2f clocks", elapsed);
                break;
            case 2:
            	inicializar();
            	// primeiro enche a fila
            	for(i = 0; i < quantidade; i++) {
					p = obterDado();
  			    	inserir(p);
  				}
            	start = (double) clock();
            	for(i = 0; i < quantidade; i++) {
   					p = remover();
   					exibirDado(p);	
				}
				finish = (double) clock();
  				elapsed = finish - start;
  				printf("\nForam utilizados %.2f clocks", elapsed);
				break;
			case 3:
				inicializar();
            	for(i = 0; i < quantidade; i++) {
					p = obterDado();
  			    	inserir(p);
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
				printf("\nEncerrando o programa...");
				break;
			default:
				printf("\nOpcao invalida. Escolha um numero de 1 a 5.");
		}
		
	} while(opcao != 5);
	
	return 0;
}
