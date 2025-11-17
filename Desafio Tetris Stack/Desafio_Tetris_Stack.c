/*
 * Desafio: Tetris Stack - Fila de Peças Futuras
 * Estrutura: Fila Circular (Queue) implementada com Array.
 */

#include <stdio.h>
#include <stdlib.h> // Para rand(), srand()
#include <time.h>   // Para time()

// 1. Definições Globais
#define TAMANHO_FILA 5 // Capacidade máxima da fila de peças

// Variável global para garantir IDs únicos
int proximoId = 0;
// Tipos de peças disponíveis para geração
const char tiposDePeca[] = {'I', 'O', 'T', 'L', 'J', 'S', 'Z'};

// 2. Structs (Atributos das Peças)
struct Peca {
    char nome; // 'I', 'O', 'T', etc.
    int id;
};

// Estrutura que gerencia a Fila Circular
struct Fila {
    struct Peca pecas[TAMANHO_FILA];
    int inicio; // Índice do primeiro elemento (frente)
    int fim;    // Índice de onde o *próximo* item será inserido (traseira)
    int total;  // Contador de quantos elementos estão na fila
};

// --- Protótipos das Funções ---
void fila_inicializar(struct Fila* f);
int fila_estaCheia(struct Fila* f);
int fila_estaVazia(struct Fila* f);
struct Peca gerarPeca();
int enqueue(struct Fila* f, struct Peca p);
struct Peca dequeue(struct Fila* f);
void exibirFila(struct Fila* f);
void exibirMenu();


// --- Função Principal (Game Loop) ---
int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));
    
    struct Fila filaDePecas;
    int opcao = -1;

    fila_inicializar(&filaDePecas);
    
    // Requisito: Inicializar a fila com 5 peças
    printf("Inicializando fila do Tetris Stack...\n");
    for (int i = 0; i < TAMANHO_FILA; i++) {
        enqueue(&filaDePecas, gerarPeca());
    }

    // Loop principal do menu
    do {
        // Exibir o estado atual (Requisito)
        exibirFila(&filaDePecas);
        exibirMenu();
        
        scanf("%d", &opcao);

        switch(opcao) {
            case 1: // Jogar peça (Dequeue)
                if (fila_estaVazia(&filaDePecas)) {
                    printf("\nFILA VAZIA! Nao ha pecas para jogar.\n");
                } else {
                    struct Peca jogada = dequeue(&filaDePecas);
                    printf("\n>>> Peca jogada: [%c %d]\n", jogada.nome, jogada.id);
                }
                break;

            case 2: // Inserir nova peça (Enqueue)
                if (fila_estaCheia(&filaDePecas)) {
                    printf("\nFILA CHEIA! Jogue uma peca para liberar espaco.\n");
                } else {
                    struct Peca nova = gerarPeca();
                    enqueue(&filaDePecas, nova);
                    printf("\n>>> Nova peca na fila: [%c %d]\n", nova.nome, nova.id);
                }
                break;
            
            case 0: // Sair
                printf("\nEncerrando Tetris Stack...\n");
                break;
            
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}


// --- Implementação das Funções ---

/**
 * Prepara a fila para ser usada (estado inicial).
 */
void fila_inicializar(struct Fila* f) {
    f->inicio = 0;
    f->fim = 0;
    f->total = 0;
    proximoId = 0; // Reinicia o contador de IDs
}

/**
 * Verifica se a fila atingiu a capacidade máxima.
 * Usamos 'total' para simplificar a verificação.
 */
int fila_estaCheia(struct Fila* f) {
    return f->total == TAMANHO_FILA;
}

/**
 * Verifica se a fila não possui elementos.
 */
int fila_estaVazia(struct Fila* f) {
    return f->total == 0;
}

/**
 * (Requisito) Gera uma nova peça automaticamente.
 */
struct Peca gerarPeca() {
    struct Peca p;
    // Sorteia um tipo de peça do vetor de tipos
    p.nome = tiposDePeca[rand() % 7]; // 7 é o número de tipos
    p.id = proximoId++; // Atribui o ID único e incrementa
    return p;
}

/**
 * (Enqueue) Adiciona uma peça ao final (fim) da fila.
 */
int enqueue(struct Fila* f, struct Peca p) {
    if (fila_estaCheia(f)) {
        return 0; // Falha na inserção
    }

    // Adiciona a peça na posição 'fim'
    f->pecas[f->fim] = p;
    
    // Atualiza o 'fim' usando módulo para a lógica circular
    f->fim = (f->fim + 1) % TAMANHO_FILA;
    
    f->total++; // Incrementa o total de itens
    return 1; // Sucesso
}

/**
 * (Dequeue) Remove e retorna a peça do início (frente) da fila.
 */
struct Peca dequeue(struct Fila* f) {
    // (A main() deve sempre verificar se a fila está vazia ANTES de chamar)
    
    // Pega a peça da posição 'inicio'
    struct Peca p = f->pecas[f->inicio];
    
    // Atualiza o 'inicio' usando módulo para a lógica circular
    f->inicio = (f->inicio + 1) % TAMANHO_FILA;
    
    f->total--; // Decrementa o total de itens
    return p;
}

/**
 * Exibe o estado atual da fila, da frente (início) para trás (fim).
 */
void exibirFila(struct Fila* f) {
    printf("\nConfira a seguir seu estado:\n");
    printf("Fila de pecas ");

    if (fila_estaVazia(f)) {
        printf("[VAZIA]\n");
        return;
    }

    // Lógica para percorrer a fila circular corretamente
    int indice = f->inicio;
    for (int i = 0; i < f->total; i++) {
        
        printf("[%c %d] ", f->pecas[indice].nome, f->pecas[indice].id);
        
        // Avança o índice de forma circular
        indice = (indice + 1) % TAMANHO_FILA;
    }
    printf("\n");
}

/**
 * (Usabilidade) Exibe o menu de opções.
 */
void exibirMenu() {
    printf("\nOpcoes de acao:\n");
    printf("1. Jogar peca (dequeue)\n");
    printf("2. Inserir nova peca (enqueue)\n");
    printf("0. Sair\n");
    printf("Escolha: ");
}