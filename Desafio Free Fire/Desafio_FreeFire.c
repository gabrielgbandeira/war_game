#include <stdio.h>
#include <string.h> // Para strcmp, strcpy e strcspn
#include <stdlib.h> 

// Define a capacidade máxima da mochila
#define CAPACIDADE_MOCHILA 10

// 1. Define a estrutura de dados para um Item
struct Item {
    char nome[30];
    char tipo[20]; 
    int quantidade;
};

// --- Protótipos das Funções ---
void inserirItem(struct Item mochila[], int* totalItens);
void removerItem(struct Item mochila[], int* totalItens);
void listarItens(struct Item mochila[], int totalItens);
void buscarItem(struct Item mochila[], int totalItens);
int buscarItemPorNome(struct Item mochila[], int totalItens, char* nome);
void limparBuffer();

// --- Função Principal (Menu) ---
int main() {
    // 3. Vetor de structs (a mochila)
    struct Item mochila[CAPACIDADE_MOCHILA];
    
    // Controla o número real de itens atualmente na mochila
    int totalItens = 0;
    int opcao = -1;

    do {
        printf("\n--- Mochila de Loot (Capacidade: %d/%d) ---\n", totalItens, CAPACIDADE_MOCHILA);
        printf("1. Adicionar Item\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens\n");
        printf("4. Buscar Item\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limparBuffer(); // Essencial para limpar o '\n' antes de um 'fgets'

        switch (opcao) {
            case 1:
                inserirItem(mochila, &totalItens);
                break;
            case 2:
                removerItem(mochila, &totalItens);
                break;
            case 3:
                listarItens(mochila, totalItens);
                break;
            case 4:
                buscarItem(mochila, totalItens);
                break;
            case 0:
                printf("Fechando mochila...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
        
        // Requisito: Listar após operações de modificação
        if (opcao == 1 || opcao == 2) {
            listarItens(mochila, totalItens);
        }

    } while (opcao != 0);

    return 0;
}


/**
 * Limpa o buffer de entrada (stdin).
 * Necessário após 'scanf' para que 'fgets' funcione corretamente.
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/**
 * Adiciona um item ao final do vetor (se houver espaço)
 */
void inserirItem(struct Item mochila[], int* totalItens) {
    if (*totalItens >= CAPACIDADE_MOCHILA) {
        printf("\nErro: A mochila esta cheia!\n");
        return;
    }

    printf("\n--- Adicionando Novo Item ---\n");
    
    // Adiciona o novo item na próxima posição livre (*totalItens)
    printf("Nome do item: ");
    fgets(mochila[*totalItens].nome, 30, stdin);
    mochila[*totalItens].nome[strcspn(mochila[*totalItens].nome, "\n")] = 0; // Remove o '\n'

    printf("Tipo (arma, municao, cura): ");
    fgets(mochila[*totalItens].tipo, 20, stdin);
    mochila[*totalItens].tipo[strcspn(mochila[*totalItens].tipo, "\n")] = 0; // Remove o '\n'

    printf("Quantidade: ");
    scanf("%d", &mochila[*totalItens].quantidade);
    limparBuffer(); // Limpa o buffer após o último scanf

    (*totalItens)++; // Incrementa o contador de itens
    
    printf("Item '%s' adicionado!\n", mochila[*totalItens - 1].nome);
}

/**
 * Exibe todos os itens cadastrados
 */
void listarItens(struct Item mochila[], int totalItens) {
    printf("\n\n--- Itens na Mochila (%d) ---\n", totalItens);

    if (totalItens == 0) {
        printf("A mochila esta vazia.\n");
        return;
    }

    for (int i = 0; i < totalItens; i++) {
        printf("[%d] %s (Tipo: %s, Qtd: %d)\n",
               i, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
    printf("-------------------------------\n");
}

/**
 * Busca sequencial por nome. 
 * Retorna o *índice* do item se encontrado, ou -1 se não.
 */
int buscarItemPorNome(struct Item mochila[], int totalItens, char* nome) {
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) { // 'strcmp' retorna 0 se iguais
            return i; // Retorna o índice
        }
    }
    return -1; // Não encontrado
}

/**
 * Interface de busca (usa a função auxiliar 'buscarItemPorNome')
 */
void buscarItem(struct Item mochila[], int totalItens) {
    char nomeBusca[30];
    printf("\nDigite o nome do item a buscar: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0; // Remove '\n'

    int indice = buscarItemPorNome(mochila, totalItens, nomeBusca);

    if (indice != -1) {
        printf("\nItem encontrado!\n");
        printf("Nome: %s (Tipo: %s, Qtd: %d)\n", 
               mochila[indice].nome, mochila[indice].tipo, mochila[indice].quantidade);
    } else {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

/**
 * Remove um item da mochila pelo nome.
 */
void removerItem(struct Item mochila[], int* totalItens) {
    if (*totalItens == 0) {
        printf("\nA mochila ja esta vazia.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\nDigite o nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = 0; // Remove '\n'

    int indice = buscarItemPorNome(mochila, totalItens, nomeBusca);

    if (indice == -1) {
        printf("\nItem '%s' nao encontrado na mochila.\n", nomeBusca);
        return;
    }

    /*
     * Lógica de Remoção em Vetor (Lista Sequencial):
     * Para "apagar" o item no 'indice', movemos todos os itens
     * da direita (i+1) uma posição para a esquerda (i).
     */
    for (int i = indice; i < (*totalItens - 1); i++) {
        mochila[i] = mochila[i + 1];
    }

    (*totalItens)--; // Decrementa o contador de itens

    printf("\nItem '%s' removido com sucesso!\n", nomeBusca);
}