#include <stdio.h>
#include <string.h> // Necessário para strcspn

// Define a estrutura de dados para um Território
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

int main() {
    
    // Cria um vetor (array) para armazenar 5 territórios
    struct Territorio territorios[5];
    int i;

    // --- 1. Cadastro dos Territórios ---
    printf("--- Cadastro de Territorios (War) ---\n");

    for (i = 0; i < 5; i++) {
        printf("\n--- Territorio %d ---\n", i + 1);

        printf("Digite o nome: ");
        // fgets é usado para ler nomes com espaços (ex: "America do Sul")
        fgets(territorios[i].nome, 30, stdin);
        // Remove o '\n' (Enter) capturado pelo fgets
        territorios[i].nome[strcspn(territorios[i].nome, "\n")] = 0;

        printf("Digite a cor: ");
        fgets(territorios[i].cor, 10, stdin);
        territorios[i].cor[strcspn(territorios[i].cor, "\n")] = 0;
        
        printf("Digite a quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);

        /* * Limpeza do buffer de entrada (stdin).
         * O scanf deixa o '\n' (Enter) no buffer, o que quebraria
         * a próxima leitura do fgets (nome) se não fosse removido.
         */
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }

    // --- 2. Exibição dos Dados Cadastrados ---
    printf("\n\n======================================\n");
    printf("  Lista de Territorios Cadastrados\n");
    printf("======================================\n");

    for (i = 0; i < 5; i++) {
        printf("\nTerritorio: %s\n", territorios[i].nome);
        printf("Cor: %s\n", territorios[i].cor);
        printf("Tropas: %d\n", territorios[i].tropas);
        printf("--------------------------------------\n");
    }

    return 0;
}