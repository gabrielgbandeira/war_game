#include <stdio.h>
#include <stdlib.h> // Para malloc, free, rand, srand
#include <string.h> // Para strcpy, strcmp, strcspn
#include <time.h>   // Para time()

// Define a estrutura de dados para um Território
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};

// --- Protótipos das Funções ---
void cadastrarTerritorios(struct Territorio* mapa, int total);
void exibirTerritorios(struct Territorio* mapa, int total);
void realizarAtaque(struct Territorio* mapa, int total);
void atacar(struct Territorio* atacante, struct Territorio* defensor);
void liberarMemoria(struct Territorio* mapa);


int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL)); 
    
    int totalTerritorios;
    struct Territorio* mapa = NULL; // Ponteiro para o vetor dinâmico
    int opcao = -1;

    printf("--- JOGO WAR ESTRUTURADO ---\n");
    printf("Quantos territorios terao no mapa? ");
    scanf("%d", &totalTerritorios);
    int c; while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer

    // 1. Alocação Dinâmica
    mapa = (struct Territorio*) calloc(totalTerritorios, sizeof(struct Territorio));
    
    if (mapa == NULL) {
        printf("Erro fatal: Falha ao alocar memoria!\n");
        return 1; 
    }

    // --- Menu Principal ---
    while(opcao != 0) {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1. Cadastrar Territorios\n");
        printf("2. Listar Territorios\n");
        printf("3. Realizar Ataque\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        while ((c = getchar()) != '\n' && c != EOF); // Limpa buffer

        switch(opcao) {
            case 1:
                cadastrarTerritorios(mapa, totalTerritorios);
                break;
            case 2:
                exibirTerritorios(mapa, totalTerritorios);
                break;
            case 3:
                realizarAtaque(mapa, totalTerritorios);
                break;
            case 0:
                printf("Encerrando o jogo...\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    }

    // Libera a memória alocada antes de sair
    liberarMemoria(mapa);
    
    return 0; 
}


/**
 * Função de Cadastro: Preenche os dados do vetor 'mapa'
 */
void cadastrarTerritorios(struct Territorio* mapa, int total) {
    printf("\n--- Cadastro de Territorios ---\n");
    
    for (int i = 0; i < total; i++) {
        printf("\n--- Territorio %d ---\n", i); 

        printf("Digite o nome: ");
        fgets(mapa[i].nome, 30, stdin);
        mapa[i].nome[strcspn(mapa[i].nome, "\n")] = 0; // Remove o '\n'

        printf("Digite a cor: ");
        fgets(mapa[i].cor, 10, stdin);
        mapa[i].cor[strcspn(mapa[i].cor, "\n")] = 0; // Remove o '\n'

        printf("Digite a quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
        
        // Limpeza do buffer de entrada (essencial pós-scanf antes de fgets)
        int c; while ((c = getchar()) != '\n' && c != EOF);
    }
}

/**
 * Função de Exibição: Mostra o estado atual de todos os territórios
 */
void exibirTerritorios(struct Territorio* mapa, int total) {
    printf("\n\n======================================\n");
    printf("     Mapa Atual dos Territorios\n");
    printf("======================================\n");
    for (int i = 0; i < total; i++) {
        printf("\n[%d] Territorio: %s (Cor: %s, Tropas: %d)\n", 
               i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
        printf("--------------------------------------\n");
    }
}

/**
 * Função de Lógica de Ataque (Simulação de Dados)
 */
void atacar(struct Territorio* atacante, struct Territorio* defensor) {
    // Simula dados de 1 a 6
    int dado_ataque = (rand() % 6) + 1;
    int dado_defesa = (rand() % 6) + 1;

    printf("... Atacante (%s) rolou: %d\n", atacante->nome, dado_ataque);
    printf("... Defensor (%s) rolou: %d\n", defensor->nome, dado_defesa);

    // Lógica de Vitória do Atacante
    if (dado_ataque > dado_defesa) {
        printf(">> VITORIA DO ATACANTE! <<\n");
        int tropasTransferidas = atacante->tropas / 2;
        
        // Defensor muda de dono (cor)
        strcpy(defensor->cor, atacante->cor);
        // Defensor recebe metade das tropas do atacante
        defensor->tropas = tropasTransferidas;
        // Atacante perde as tropas transferidas
        atacante->tropas = atacante->tropas - tropasTransferidas;

        printf("%s conquistou %s!\n", atacante->nome, defensor->nome);

    } else {
        // Lógica de Derrota do Atacante (Empate ou Perda)
        printf(">> VITORIA DO DEFENSOR! <<\n");
        if (atacante->tropas > 0) {
            atacante->tropas--; // Atacante perde 1 tropa
            printf("Atacante (%s) perdeu 1 tropa.\n", atacante->nome);
        }
    }
}

/**
 * Função de Interface de Ataque (Seleção e Validação)
 */
void realizarAtaque(struct Territorio* mapa, int total) {
    int idxAtacante, idxDefensor;

    printf("\n--- Realizar Ataque ---\n");
    exibirTerritorios(mapa, total); 
    
    printf("Escolha o indice do territorio ATACANTE (0 a %d): ", total - 1);
    scanf("%d", &idxAtacante);
    printf("Escolha o indice do territorio DEFENSOR (0 a %d): ", total - 1);
    scanf("%d", &idxDefensor);
    int c; while ((c = getchar()) != '\n' && c != EOF); // Limpa buffer

    // --- Validações de regras ---
    if (idxAtacante < 0 || idxAtacante >= total || idxDefensor < 0 || idxDefensor >= total || idxAtacante == idxDefensor) {
        printf("\nErro: Indices invalidos ou iguais!\n");
        return;
    }
    
    // Validação de cor
    if (strcmp(mapa[idxAtacante].cor, mapa[idxDefensor].cor) == 0) {
        printf("\nErro: Nao pode atacar um territorio da sua propria cor!\n");
        return;
    }
    
    // Validação de tropas mínimas
    if (mapa[idxAtacante].tropas <= 1) {
        printf("\nErro: O territorio atacante precisa ter mais de 1 tropa!\n");
        return;
    }

    // Se válido, chama a função de lógica de ataque
    printf("\nIniciando ataque de %s contra %s...\n", 
           mapa[idxAtacante].nome, 
           mapa[idxDefensor].nome);
           
    atacar( &mapa[idxAtacante], &mapa[idxDefensor] );
}


/**
 * Função de Liberação de Memória
 */
void liberarMemoria(struct Territorio* mapa) {
    printf("Liberando memoria alocada...\n");
    free(mapa); 
    mapa = NULL;
}