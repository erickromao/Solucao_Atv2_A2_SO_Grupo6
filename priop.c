/**
	Compilar: gcc -Wall priop.c -o priop
	Executar: ./priop 1.out < 1.in
*/
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
	int dado;
	struct No *prox;
} No;

typedef struct Fila {
	No *inicio;
	No *fim;
	int tamanho;
} Fila;

void inicializar(Fila *f) {
	f->inicio = NULL;
	f->fim = NULL;
	f->tamanho = 0;
}

int vazia(Fila *f) {
	return f->tamanho == 0;
}

void enfileirar(Fila *f, int dado) {
	No *novo = (No *)malloc(sizeof(No));
	novo->dado = dado;
	novo->prox = NULL;

	if (vazia(f)) {
		f->inicio = novo;
	} else {
		f->fim->prox = novo;
	}
	f->fim = novo;
	f->tamanho++;
}

int maior_prioridade(Fila *f, int *prioridades) {
	if (vazia(f)) return -1;

	int max_prio = -1;
	No *atual = f->inicio;
	while (atual != NULL) {
		if (prioridades[atual->dado] > max_prio) {
			max_prio = prioridades[atual->dado];
		}
		atual = atual->prox;
	}
	return max_prio;
}

int desenfileirar_prioridade(Fila *f, int *prioridades) {
	if (vazia(f)) return -1;

	No *melhor_ant = NULL;
	No *melhor = f->inicio;
	No *ant = NULL;
	No *atual = f->inicio;

	while (atual != NULL) {
		if (prioridades[atual->dado] > prioridades[melhor->dado]) {
			melhor_ant = ant;
			melhor = atual;
		}
		ant = atual;
		atual = atual->prox;
	}

	int dado = melhor->dado;

	if (melhor == f->inicio) {
		f->inicio = melhor->prox;
	} else {
		melhor_ant->prox = melhor->prox;
	}

	if (melhor == f->fim) {
		f->fim = melhor_ant;
	}

	free(melhor);
	f->tamanho--;
	return dado;
}

int main(int argc, char *argv[]) {
	int linha = 0, pos = 0, secao = 1, valor, q_tarefas;

	scanf("%d\n", &q_tarefas);
	linha++;

	int ingresso[q_tarefas], duracao[q_tarefas], prioridade[q_tarefas];

	secao++;

	while (scanf("%d\n", &valor) != EOF) {
		if (secao == 2) ingresso[pos++] = valor;
		if (secao == 3) duracao[pos++] = valor;
		if (secao == 4) prioridade[pos++] = valor;

		if (linha % q_tarefas == 0) {
			switch(secao) {
				case 2: pos = 0; break;
				case 3: pos = 0; break;
				case 4: pos = 0; break;
			}
			secao++;
		}
		linha++;
	}

	int restante[q_tarefas];
	for (int i = 0; i < q_tarefas; i++)
		restante[i] = duracao[i];

	FILE *arq = fopen(argv[1], "w");
	if (arq) {
		fprintf(arq, "PRIOp\n");
		fprintf(arq, "%d\n", q_tarefas);
		for (int i = 0; i < q_tarefas; i++)
			fprintf(arq, "%d\n", ingresso[i]);

		Fila fila_prontos;
		inicializar(&fila_prontos);

		int tarefa_atual = -1;
		int tarefas_concluidas = 0;
		int tempo = 0;

		while (tarefas_concluidas < q_tarefas) {
			for (int i = 0; i < q_tarefas; i++) {
				if (ingresso[i] == tempo)
					enfileirar(&fila_prontos, i);
			}

			if (tarefa_atual == -1) {
				if (!vazia(&fila_prontos))
					tarefa_atual = desenfileirar_prioridade(&fila_prontos, prioridade);
			} else {
				if (!vazia(&fila_prontos)) {
					int max_prio = maior_prioridade(&fila_prontos, prioridade);
					if (max_prio > prioridade[tarefa_atual]) {
						enfileirar(&fila_prontos, tarefa_atual);
						tarefa_atual = desenfileirar_prioridade(&fila_prontos, prioridade);
					}
				}
			}

			if (tarefa_atual != -1) {
				fprintf(arq, "%d\n", tarefa_atual + 1);
				restante[tarefa_atual]--;

				if (restante[tarefa_atual] == 0) {
					tarefas_concluidas++;
					tarefa_atual = -1;
				}
			}

			tempo++;
		}

		fclose(arq);
	} else {
		printf("Erro ao tentar abrir arquivo.");
	}

	return 0;
}
