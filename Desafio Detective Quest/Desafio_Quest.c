#include <stdio.h>
#include <stdlib.h> // Para malloc, free, exit
#include <string.h> // Para strcpy

/**
 * Define a estrutura de uma Sala (Nó da Árvore).
 */
struct Sala {
    char nome[50];
    struct Sala* esquerda; // Ponteiro para o filho da esquerda
    struct Sala* direita;  // Ponteiro para o filho da direita
};

// --- Protótipos ---
struct Sala* criarSala(char* nome);
void explorarSalas(struct Sala* salaAtual);
void liberarMapa(struct Sala* sala);


/**
 * Função Principal: Monta o mapa (árvore) e inicia a exploração.
 */
int main() {
    // 1. Montagem estática da Árvore (Mapa)
    printf("Carregando mapa da mansao...\n");
    
    struct Sala* raiz = criarSala("Hall de Entrada");
    
    raiz->esquerda = criarSala("Sala de Jantar");
    raiz->direita = criarSala("Biblioteca");
    
    raiz->esquerda->esquerda = criarSala("Cozinha"); 
    
    raiz->direita->esquerda = criarSala("Escritorio");
    raiz->direita->direita = criarSala("Jardim de Inverno");
    
    raiz->direita->direita->esquerda = criarSala("Estufa"); 

    // 2. Iniciar Exploração a partir da raiz
    explorarSalas(raiz);

    // 3. Limpar memória (Boa prática)
    printf("\nSaindo da mansao...\n");
    liberarMapa(raiz);
    
    return 0;
}


/**
 * Aloca memória (malloc) para uma nova sala e define seus valores.
 */
struct Sala* criarSala(char* nome) {
    // 1. Aloca memória
    struct Sala* novaSala = (struct Sala*) malloc(sizeof(struct Sala));
    
    // 2. Verifica falha na alocação
    if (novaSala == NULL) {
        printf("Erro fatal: Falha ao alocar memoria!\n");
        exit(1); 
    }
    
    // 3. Inicializa os campos
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL; // Nós novos começam sem filhos
    novaSala->direita = NULL;
    
    return novaSala;
}

/**
 * Controla o loop de navegação interativa do jogador.
 */
void explorarSalas(struct Sala* salaAtual) {
    struct Sala* atual = salaAtual; 
    char escolha;

    while (1) {
        printf("\n----------------------------------------\n");
        printf("Voce esta em: %s\n", atual->nome);

        // Verifica se é um nó-folha (sem saídas)
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("\nEste e um beco sem saida. Fim da exploracao.\n");
            break; // Encerra o loop
        }

        printf("\nEscolha seu caminho:\n");
        if (atual->esquerda != NULL) {
            printf("[e] Ir para a Esquerda (%s)\n", atual->esquerda->nome);
        }
        if (atual->direita != NULL) {
            printf("[d] Ir para a Direita (%s)\n", atual->direita->nome);
        }
        printf("[s] Sair da mansao\n");
        printf("Escolha: ");

        // O espaço antes de "%c" é crucial para ignorar o 'Enter' anterior
        scanf(" %c", &escolha);

        // Atualiza o ponteiro 'atual' com base na escolha
        if (escolha == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda; 
        } else if (escolha == 'd' && atual->direita != NULL) {
            atual = atual->direita; 
        } else if (escolha == 's') {
            printf("Voce decidiu sair da mansao...\n");
            break; // Encerra o loop
        } else {
            printf("Caminho invalido ou inexistente.\n");
        }
    } 
}

/**
 * Libera a memória alocada para a árvore (percurso pós-ordem).
 */
void liberarMapa(struct Sala* sala) {
    if (sala == NULL) {
        return;
    }
    // 1. Libera os filhos primeiro
    liberarMapa(sala->esquerda);
    liberarMapa(sala->direita);
    
    // 2. Libera o nó atual (pai)
    free(sala);
}