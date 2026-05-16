#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[20];
    int tropas;
} Territorio;

// =====================================================
// FUNÇÃO PARA CADASTRAR TERRITÓRIOS
// =====================================================
void cadastrarTerritorios(Territorio *mapa, int quantidade) {

    printf("\n========== CADASTRO DOS TERRITORIOS ==========\n");

    for (int i = 0; i < quantidade; i++) {

        printf("\n--- Territorio %d ---\n", i + 1);

        printf("Nome do territorio: ");
        fgets((mapa + i)->nome, 30, stdin);
        (mapa + i)->nome[strcspn((mapa + i)->nome, "\n")] = '\0';

        printf("Cor do exercito: ");
        fgets((mapa + i)->cor, 20, stdin);
        (mapa + i)->cor[strcspn((mapa + i)->cor, "\n")] = '\0';

        printf("Numero de tropas: ");
        scanf("%d", &(mapa + i)->tropas);

        getchar();
    }
}

// =====================================================
// FUNÇÃO PARA MOSTRAR O MAPA
// =====================================================
void mostrarMapa(Territorio *mapa, int quantidade) {

    printf("\n========================================\n");
    printf("          MAPA DO MUNDO");
    printf("\n========================================\n");

    for (int i = 0; i < quantidade; i++) {

        printf("%d. %-12s (Exercito: %-10s , Tropas: %d)\n",
               i + 1,
               mapa[i].nome,
               mapa[i].cor,
               mapa[i].tropas);
    }

    printf("========================================\n");
}

// =====================================================
// FUNÇÃO PARA ATRIBUIR MISSÃO
// =====================================================
void atribuirMissao(char *missao,
                    char *corJogador,
                    Territorio *mapa,
                    int quantidade) {

    int indice;
    char corAlvo[20];

    do {

        indice = rand() % quantidade;

        strcpy(corAlvo, mapa[indice].cor);

    } while (strcmp(corAlvo, corJogador) == 0);

    sprintf(missao,
            "Destruir o exercito %s.",
            corAlvo);
}

// =====================================================
// FUNÇÃO PARA EXIBIR MISSÃO
// =====================================================
void exibirMissao(char *missao,
                  char *corJogador) {

    printf("\n--- SUA MISSAO (Exercito %s) ---\n",
           corJogador);

    printf("%s\n", missao);
}

// =====================================================
// FUNÇÃO DE ATAQUE
// =====================================================
void atacar(Territorio *atacante,
             Territorio *defensor) {

    int dadoAtaque;
    int dadoDefesa;

    dadoAtaque = (rand() % 6) + 1;
    dadoDefesa = (rand() % 6) + 1;

    printf("\n--- RESULTADO DA BATALHA ---\n");

    printf("Ataque (%s): %d | Defesa (%s): %d\n",
           atacante->nome,
           dadoAtaque,
           defensor->nome,
           dadoDefesa);

    // =========================================
    // VITÓRIA DO ATAQUE
    // =========================================
    if (dadoAtaque > dadoDefesa) {

        defensor->tropas--;

        printf("VITORIA DO ATAQUE! O defensor perdeu 1 tropa.\n");

        // TERRITÓRIO CONQUISTADO
        if (defensor->tropas <= 0) {

            printf("CONQUISTA! %s agora pertence ao exercito %s!\n",
                   defensor->nome,
                   atacante->cor);

            strcpy(defensor->cor,
                   atacante->cor);

            defensor->tropas = atacante->tropas / 2;

            if (defensor->tropas < 1) {

                defensor->tropas = 1;
            }
        }
    }

    // =========================================
    // VITÓRIA DA DEFESA
    // =========================================
    else {

        atacante->tropas--;

        printf("VITORIA DA DEFESA! O atacante perdeu 1 tropa.\n");

        if (atacante->tropas < 1) {

            atacante->tropas = 1;
        }
    }
}

// =====================================================
// FUNÇÃO PARA VERIFICAR MISSÃO
// =====================================================
int verificarMissao(char *missao,
                    Territorio *mapa,
                    int quantidade) {

    char corAlvo[20];

    sscanf(missao,
           "Destruir o exercito %s",
           corAlvo);

    corAlvo[strcspn(corAlvo, ".")] = '\0';

    for (int i = 0; i < quantidade; i++) {

        if (strcmp(mapa[i].cor,
                   corAlvo) == 0) {

            return 0;
        }
    }

    return 1;
}

// =====================================================
// FUNÇÃO PARA LIBERAR MEMÓRIA
// =====================================================
void liberarMemoria(Territorio *mapa,
                    char *missaoJogador) {

    free(mapa);

    free(missaoJogador);

    printf("\nMemoria liberada com sucesso!\n");
}

// =====================================================
// FUNÇÃO PRINCIPAL
// =====================================================
int main() {

    setlocale(LC_ALL, "Portuguese");

    srand(time(NULL));

    int quantidade;

    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &quantidade);

    getchar();

    // =========================================
    // ALOCAÇÃO DINÂMICA DOS TERRITÓRIOS
    // =========================================
    Territorio *mapa;

    mapa = (Territorio *) calloc(quantidade,
                                 sizeof(Territorio));

    if (mapa == NULL) {

        printf("Erro ao alocar memoria!\n");

        return 1;
    }

    // =========================================
    // CADASTRO
    // =========================================
    cadastrarTerritorios(mapa,
                          quantidade);

    // =========================================
    // DEFINE O EXÉRCITO DO JOGADOR
    // =========================================
    char corJogador[20];

    printf("\nQual exercito sera o jogador? ");
    fgets(corJogador, 20, stdin);

    corJogador[strcspn(corJogador, "\n")] = '\0';

    // =========================================
    // ALOCAÇÃO DA MISSÃO
    // =========================================
    char *missaoJogador;

    missaoJogador = (char *) malloc(100 * sizeof(char));

    if (missaoJogador == NULL) {

        printf("Erro ao alocar memoria da missao!\n");

        free(mapa);

        return 1;
    }

    // =========================================
    // ATRIBUI MISSÃO
    // =========================================
    atribuirMissao(missaoJogador,
                   corJogador,
                   mapa,
                   quantidade);

    int opcao;

    int atacante;
    int defensor;

    // =========================================
    // LOOP PRINCIPAL
    // =========================================
    while (1) {

        mostrarMapa(mapa,
                    quantidade);

        exibirMissao(missaoJogador,
                     corJogador);

        printf("\n--- MENU DE ACOES ---\n");

        printf("1 - Atacar\n");
        printf("2 - Verificar Missao\n");
        printf("0 - Sair\n");

        printf("Escolha sua acao: ");
        scanf("%d", &opcao);

        getchar();

        // =====================================
        // SAIR
        // =====================================
        if (opcao == 0) {

            break;
        }

        // =====================================
        // ATACAR
        // =====================================
        else if (opcao == 1) {

            printf("\n--- FASE DE ATAQUE ---\n");

            printf("Escolha o territorio atacante ");
            printf("(1 a %d): ",
                   quantidade);

            scanf("%d", &atacante);

            printf("Escolha o territorio defensor ");
            printf("(1 a %d): ",
                   quantidade);

            scanf("%d", &defensor);

            getchar();

            atacante--;
            defensor--;

            // ================================
            // VALIDAÇÕES
            // ================================
            if (atacante < 0 || atacante >= quantidade ||
                defensor < 0 || defensor >= quantidade) {

                printf("\nTerritorio invalido!\n");

                continue;
            }

            if (atacante == defensor) {

                printf("\nUm territorio nao pode atacar ele mesmo!\n");

                continue;
            }

            if (strcmp(mapa[atacante].cor,
                       mapa[defensor].cor) == 0) {

                printf("\nVoce nao pode atacar um territorio do mesmo exercito!\n");

                continue;
            }

            atacar(&mapa[atacante],
                    &mapa[defensor]);

            printf("\nPressione Enter para continuar...");
            getchar();
        }

        // =====================================
        // VERIFICAR MISSÃO
        // =====================================
        else if (opcao == 2) {

            if (verificarMissao(missaoJogador,
                                mapa,
                                quantidade)) {

                printf("\n====================================\n");
                printf("MISSAO CUMPRIDA!\n");
                printf("VOCE VENCEU O JOGO!\n");
                printf("====================================\n");

                break;
            }

            else {

                printf("\nMissao ainda nao concluida.\n");
            }

            printf("\nPressione Enter para continuar...");
            getchar();
        }

        else {

            printf("\nOpcao invalida!\n");
        }
    }

    // =========================================
    // LIBERA MEMÓRIA
    // =========================================
    liberarMemoria(mapa,
                   missaoJogador);

    return 0;
}