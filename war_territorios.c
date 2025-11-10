/*
 * Sistema de Combate de Territórios - Jogo War Interativo com Missões Estratégicas
 * 
 * Descrição: Este programa implementa um sistema completo do jogo War com missões
 * estratégicas individuais, utilizando estruturas de dados avançadas, ponteiros,
 * alocação dinâmica e modularização extensiva. O sistema gerencia jogadores com
 * missões específicas e verifica condições de vitória baseadas em objetivos.
 * 
 * Funcionalidades do Nível Mestre:
 * - Sistema de missões estratégicas aleatórias para jogadores
 * - Alocação dinâmica de territórios e missões (malloc/calloc)
 * - Verificação automática de condições de vitória
 * - Simulação de ataques com dados aleatórios
 * - Transferência de controle e tropas entre exércitos
 * - Modularização completa com funções especializadas
 * - Gerenciamento avançado de memória
 * - Interface intuitiva para múltiplos jogadores
 * 
 * Autor: Mateus
 * Data: 10/11/2025
 * Disciplina: Estruturas de Dados - Nível Mestre
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definição da estrutura que representa um território no jogo War
typedef struct {
    char nome[30];    // Nome do território (ex: "Brasil", "Argentina")
    char cor[10];     // Cor do exército que controla o território
    int tropas;       // Quantidade de tropas posicionadas no território
} Territorio;

// Definição da estrutura que representa um jogador com sua missão estratégica
typedef struct {
    char nome[20];    // Nome do jogador
    char cor[10];     // Cor do exército do jogador
    char* missao;     // Ponteiro para a missão estratégica do jogador (alocada dinamicamente)
    int ativo;        // Flag para indicar se o jogador ainda está ativo no jogo
    int venceu;       // Flag para indicar se o jogador cumpriu sua missão
} Jogador;

// Constantes do jogo
#define MAX_MISSOES 8
#define TAM_MISSAO 150

// Vetor global de missões estratégicas predefinidas
char* missoesEstrategicas[MAX_MISSOES] = {
    "Conquistar pelo menos 3 territorios consecutivos da mesma cor",
    "Eliminar completamente todas as tropas da cor vermelha do mapa",
    "Controlar territorios com pelo menos 100 tropas no total",
    "Conquistar todos os territorios que comecam com a letra 'A'",
    "Ter pelo menos 5 territorios sob seu controle simultaneamente",
    "Eliminar pelo menos 50 tropas inimigas em combates",
    "Controlar territorios em pelo menos 3 cores diferentes",
    "Conquistar o territorio com maior numero inicial de tropas"
};

// =================== DECLARAÇÃO DAS FUNÇÕES ===================

/**
 * Função: alocarTerritorios
 * Descrição: Aloca memória dinamicamente para um vetor de territórios
 * Parâmetros: numTerritorios - quantidade de territórios a alocar
 * Retorno: ponteiro para o vetor alocado ou NULL em caso de erro
 */
Territorio* alocarTerritorios(int numTerritorios);

/**
 * Função: alocarJogadores
 * Descrição: Aloca memória dinamicamente para um vetor de jogadores
 * Parâmetros: numJogadores - quantidade de jogadores a alocar
 * Retorno: ponteiro para o vetor alocado ou NULL em caso de erro
 */
Jogador* alocarJogadores(int numJogadores);

/**
 * Função: cadastrarJogadores
 * Descrição: Realiza o cadastro interativo dos jogadores
 * Parâmetros: jogadores - ponteiro para o vetor de jogadores
 *            numJogadores - quantidade de jogadores a cadastrar
 */
void cadastrarJogadores(Jogador* jogadores, int numJogadores);

/**
 * Função: atribuirMissao
 * Descrição: Sorteia e atribui uma missão estratégica aleatória para um jogador
 * Parâmetros: destino - ponteiro para onde armazenar a missão
 *            missoes - vetor de strings com as missões disponíveis
 *            totalMissoes - número total de missões disponíveis
 */
void atribuirMissao(char* destino, char* missoes[], int totalMissoes);

/**
 * Função: exibirMissao
 * Descrição: Exibe a missão de um jogador (passagem por valor)
 * Parâmetros: nomeJogador - nome do jogador
 *            missao - string com a missão do jogador
 */
void exibirMissao(char* nomeJogador, char* missao);

/**
 * Função: cadastrarTerritorios
 * Descrição: Realiza o cadastro interativo dos territórios
 * Parâmetros: territorios - ponteiro para o vetor de territórios
 *            numTerritorios - quantidade de territórios a cadastrar
 */
void cadastrarTerritorios(Territorio* territorios, int numTerritorios);

/**
 * Função: exibirTerritorios
 * Descrição: Exibe todos os territórios cadastrados de forma organizada
 * Parâmetros: territorios - ponteiro para o vetor de territórios
 *            numTerritorios - quantidade de territórios a exibir
 */
void exibirTerritorios(Territorio* territorios, int numTerritorios);

/**
 * Função: atacar
 * Descrição: Simula um ataque entre dois territórios usando dados aleatórios
 * Parâmetros: atacante - ponteiro para o território atacante
 *            defensor - ponteiro para o território defensor
 * Retorno: 1 se houve conquista, 0 caso contrário
 */
int atacar(Territorio* atacante, Territorio* defensor);

/**
 * Função: verificarMissao
 * Descrição: Verifica se a missão de um jogador foi cumprida (passagem por referência)
 * Parâmetros: missao - string com a missão do jogador
 *            mapa - ponteiro para o vetor de territórios
 *            tamanho - quantidade de territórios no mapa
 *            corJogador - cor do jogador para verificações específicas
 * Retorno: 1 se a missão foi cumprida, 0 caso contrário
 */
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador);

/**
 * Função: executarTurnos
 * Descrição: Gerencia o sistema de turnos entre jogadores com verificação de vitória
 * Parâmetros: territorios - ponteiro para o vetor de territórios
 *            numTerritorios - quantidade total de territórios
 *            jogadores - ponteiro para o vetor de jogadores
 *            numJogadores - quantidade total de jogadores
 */
void executarTurnos(Territorio* territorios, int numTerritorios, Jogador* jogadores, int numJogadores);

/**
 * Função: liberarMemoria
 * Descrição: Libera toda a memória alocada dinamicamente (territórios e missões)
 * Parâmetros: territorios - ponteiro para o vetor de territórios
 *            jogadores - ponteiro para o vetor de jogadores
 *            numJogadores - quantidade de jogadores para liberar as missões
 */
void liberarMemoria(Territorio* territorios, Jogador* jogadores, int numJogadores);

// =================== IMPLEMENTAÇÃO DAS FUNÇÕES ===================

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));
    
    int numTerritorios, numJogadores;
    
    // Exibição do cabeçalho do sistema
    printf("===============================================\n");
    printf("  SISTEMA DE COMBATE DE TERRITORIOS - WAR\n");
    printf("   *** NIVEL MESTRE - MISSOES ESTRATEGICAS ***\n");
    printf("===============================================\n\n");
    
    // Solicita ao usuário o número de jogadores
    printf("Quantos jogadores participarao? (2-6): ");
    scanf("%d", &numJogadores);
    
    // Validação de jogadores
    if (numJogadores < 2 || numJogadores > 6) {
        printf("Erro: Numero de jogadores deve ser entre 2 e 6!\n");
        return 1;
    }
    
    // Solicita ao usuário o número de territórios
    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &numTerritorios);
    
    // Validação de entrada
    if (numTerritorios <= 0) {
        printf("Erro: Numero de territorios deve ser positivo!\n");
        return 1;
    }
    
    // Aloca memória dinamicamente para os jogadores
    Jogador* jogadores = alocarJogadores(numJogadores);
    if (jogadores == NULL) {
        printf("Erro: Falha na alocacao de memoria para jogadores!\n");
        return 1;
    }
    
    // Aloca memória dinamicamente para os territórios
    Territorio* territorios = alocarTerritorios(numTerritorios);
    if (territorios == NULL) {
        printf("Erro: Falha na alocacao de memoria para territorios!\n");
        liberarMemoria(territorios, jogadores, numJogadores);
        return 1;
    }
    
    // Limpa o buffer após scanf
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    // Executa o cadastro dos jogadores
    cadastrarJogadores(jogadores, numJogadores);
    
    // Executa o cadastro dos territórios
    cadastrarTerritorios(territorios, numTerritorios);
    
    // Exibe os territórios cadastrados
    exibirTerritorios(territorios, numTerritorios);
    
    // Exibe as missões dos jogadores
    printf("\n===============================================\n");
    printf("  MISSOES ESTRATEGICAS DOS JOGADORES\n");
    printf("===============================================\n");
    for (int i = 0; i < numJogadores; i++) {
        exibirMissao((jogadores + i)->nome, (jogadores + i)->missao);
    }
    
    // Executa o sistema de turnos com verificação de missões
    executarTurnos(territorios, numTerritorios, jogadores, numJogadores);
    
    // Exibe o estado final dos territórios
    printf("\n===============================================\n");
    printf("  ESTADO FINAL DOS TERRITORIOS\n");
    printf("===============================================\n");
    exibirTerritorios(territorios, numTerritorios);
    
    // Libera a memória alocada
    liberarMemoria(territorios, jogadores, numJogadores);
    
    printf("\nSistema encerrado com sucesso!\n");
    printf("Memoria liberada adequadamente.\n");
    
    return 0;
}

// =================== IMPLEMENTAÇÃO DAS FUNÇÕES ===================

Territorio* alocarTerritorios(int numTerritorios) {
    // Usa calloc para alocar e inicializar com zeros
    Territorio* territorios = (Territorio*)calloc(numTerritorios, sizeof(Territorio));
    
    if (territorios == NULL) {
        printf("Erro: Nao foi possivel alocar memoria para %d territorios.\n", numTerritorios);
        return NULL;
    }
    
    printf("Memoria alocada com sucesso para %d territorios.\n\n", numTerritorios);
    return territorios;
}

Jogador* alocarJogadores(int numJogadores) {
    // Usa calloc para alocar e inicializar com zeros
    Jogador* jogadores = (Jogador*)calloc(numJogadores, sizeof(Jogador));
    
    if (jogadores == NULL) {
        printf("Erro: Nao foi possivel alocar memoria para %d jogadores.\n", numJogadores);
        return NULL;
    }
    
    printf("Memoria alocada com sucesso para %d jogadores.\n", numJogadores);
    return jogadores;
}

void cadastrarJogadores(Jogador* jogadores, int numJogadores) {
    printf("\n>>> CADASTRO DE JOGADORES <<<\n");
    printf("Por favor, cadastre %d jogadores.\n\n", numJogadores);
    
    // Cores disponíveis para os jogadores
    char* coresDisponiveis[] = {"Vermelho", "Azul", "Verde", "Amarelo", "Roxo", "Laranja"};
    
    for (int i = 0; i < numJogadores; i++) {
        printf("--- Jogador %d ---\n", i + 1);
        
        // Entrada do nome do jogador
        printf("Nome do jogador: ");
        fgets((jogadores + i)->nome, sizeof((jogadores + i)->nome), stdin);
        (jogadores + i)->nome[strcspn((jogadores + i)->nome, "\n")] = '\0';
        
        // Atribui cor automaticamente
        strcpy((jogadores + i)->cor, coresDisponiveis[i]);
        printf("Cor atribuida: %s\n", (jogadores + i)->cor);
        
        // Aloca memória dinamicamente para a missão
        (jogadores + i)->missao = (char*)malloc(TAM_MISSAO * sizeof(char));
        if ((jogadores + i)->missao == NULL) {
            printf("Erro: Falha na alocacao de memoria para missao do jogador %s.\n", 
                   (jogadores + i)->nome);
            return;
        }
        
        // Atribui uma missão aleatória
        atribuirMissao((jogadores + i)->missao, missoesEstrategicas, MAX_MISSOES);
        
        // Inicializa flags do jogador
        (jogadores + i)->ativo = 1;
        (jogadores + i)->venceu = 0;
        
        printf("Missao atribuida com sucesso!\n\n");
    }
}

void atribuirMissao(char* destino, char* missoes[], int totalMissoes) {
    // Sorteia uma missão aleatória
    int indiceSorteado = rand() % totalMissoes;
    
    // Copia a missão sorteada para o destino usando strcpy
    strcpy(destino, missoes[indiceSorteado]);
}

void exibirMissao(char* nomeJogador, char* missao) {
    printf(">>> %s <<<\n", nomeJogador);
    printf("Missao: %s\n", missao);
    printf("-----------------------------------------------\n");
}

void cadastrarTerritorios(Territorio* territorios, int numTerritorios) {
    printf(">>> CADASTRO DE TERRITORIOS <<<\n");
    printf("Por favor, cadastre %d territorios.\n\n", numTerritorios);
    
    // Laço de repetição para entrada dos dados dos territórios
    for (int i = 0; i < numTerritorios; i++) {
        printf("--- Territorio %d ---\n", i + 1);
        
        // Entrada do nome do território usando ponteiro
        printf("Nome do territorio: ");
        fgets((territorios + i)->nome, sizeof((territorios + i)->nome), stdin);
        (territorios + i)->nome[strcspn((territorios + i)->nome, "\n")] = '\0';
        
        // Entrada da cor do exército usando ponteiro
        printf("Cor do exercito: ");
        fgets((territorios + i)->cor, sizeof((territorios + i)->cor), stdin);
        (territorios + i)->cor[strcspn((territorios + i)->cor, "\n")] = '\0';
        
        // Entrada do número de tropas usando ponteiro
        printf("Numero de tropas: ");
        scanf("%d", &(territorios + i)->tropas);
        
        // Validação do número de tropas
        if ((territorios + i)->tropas <= 0) {
            printf("Aviso: Territorio sem tropas! Definindo 1 tropa minima.\n");
            (territorios + i)->tropas = 1;
        }
        
        // Limpa o buffer após scanf
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        
        printf("\n");
    }
}

void exibirTerritorios(Territorio* territorios, int numTerritorios) {
    printf("\n===============================================\n");
    printf("  TERRITORIOS CADASTRADOS\n");
    printf("===============================================\n\n");
    
    // Laço de repetição para exibir os dados usando ponteiros
    for (int i = 0; i < numTerritorios; i++) {
        printf(">>> Territorio %d <<<\n", i + 1);
        printf("  Nome.........: %s\n", (territorios + i)->nome);
        printf("  Cor..........: %s\n", (territorios + i)->cor);
        printf("  Tropas.......: %d\n", (territorios + i)->tropas);
        printf("-----------------------------------------------\n");
    }
    
    printf("Total de territorios registrados: %d\n", numTerritorios);
}

int atacar(Territorio* atacante, Territorio* defensor) {
    printf("\n>>> SIMULACAO DE ATAQUE <<<\n");
    printf("Atacante: %s (%s) com %d tropas\n", 
           atacante->nome, atacante->cor, atacante->tropas);
    printf("Defensor: %s (%s) com %d tropas\n", 
           defensor->nome, defensor->cor, defensor->tropas);
    
    // Simula rolagem de dados para atacante e defensor
    int dadoAtacante = (rand() % 6) + 1;  // Dado de 1 a 6
    int dadoDefensor = (rand() % 6) + 1;  // Dado de 1 a 6
    
    printf("\nRolagem dos dados:\n");
    printf("Atacante rolou: %d\n", dadoAtacante);
    printf("Defensor rolou: %d\n", dadoDefensor);
    
    // Determina o resultado do ataque
    if (dadoAtacante > dadoDefensor) {
        printf("\n*** ATACANTE VENCEU! ***\n");
        
        // Salva dados originais para exibição
        char corOriginal[10];
        strcpy(corOriginal, defensor->cor);
        int tropasOriginais = defensor->tropas;
        
        // Transfere o controle do território
        strcpy(defensor->cor, atacante->cor);
        
        // Transfere metade das tropas do atacante (mínimo 1)
        int tropasTransferidas = (atacante->tropas / 2);
        if (tropasTransferidas < 1) tropasTransferidas = 1;
        
        defensor->tropas = tropasTransferidas;
        atacante->tropas -= tropasTransferidas;
        
        printf("O territorio %s mudou de %s para %s!\n", 
               defensor->nome, corOriginal, defensor->cor);
        printf("Tropas transferidas: %d\n", tropasTransferidas);
        printf("Tropas restantes no atacante: %d\n", atacante->tropas);
        
        return 1; // Houve conquista
        
    } else {
        printf("\n*** DEFENSOR RESISTIU! ***\n");
        
        // Atacante perde uma tropa (se tiver mais de 1)
        if (atacante->tropas > 1) {
            atacante->tropas--;
            printf("O atacante %s perdeu 1 tropa. Tropas restantes: %d\n", 
                   atacante->nome, atacante->tropas);
        } else {
            printf("O atacante %s nao pode perder mais tropas (minimo: 1).\n", 
                   atacante->nome);
        }
        
        return 0; // Não houve conquista
    }
}

int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador) {
    // Análise simples das missões baseada em palavras-chave
    
    // Missão: Conquistar pelo menos 3 territorios consecutivos da mesma cor
    if (strstr(missao, "3 territorios consecutivos") != NULL) {
        int territoriosCor = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                territoriosCor++;
            }
        }
        return territoriosCor >= 3;
    }
    
    // Missão: Eliminar completamente todas as tropas da cor vermelha
    if (strstr(missao, "cor vermelha") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, "Vermelho") == 0) {
                return 0; // Ainda existe território vermelho
            }
        }
        return 1; // Não há mais territórios vermelhos
    }
    
    // Missão: Controlar territorios com pelo menos 100 tropas no total
    if (strstr(missao, "100 tropas no total") != NULL) {
        int totalTropas = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                totalTropas += (mapa + i)->tropas;
            }
        }
        return totalTropas >= 100;
    }
    
    // Missão: Conquistar todos os territorios que comecam com a letra 'A'
    if (strstr(missao, "letra 'A'") != NULL) {
        for (int i = 0; i < tamanho; i++) {
            if ((mapa + i)->nome[0] == 'A' || (mapa + i)->nome[0] == 'a') {
                if (strcmp((mapa + i)->cor, corJogador) != 0) {
                    return 0; // Ainda há território com 'A' não conquistado
                }
            }
        }
        return 1; // Todos os territórios com 'A' foram conquistados
    }
    
    // Missão: Ter pelo menos 5 territorios sob seu controle
    if (strstr(missao, "5 territorios sob seu controle") != NULL) {
        int territoriosControlados = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                territoriosControlados++;
            }
        }
        return territoriosControlados >= 5;
    }
    
    // Missão: Eliminar pelo menos 50 tropas inimigas em combates
    // (Esta é mais complexa e requereria um contador global - simplificada)
    if (strstr(missao, "50 tropas inimigas") != NULL) {
        // Simplificação: verifica se tem muitos territórios controlados
        int territoriosControlados = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                territoriosControlados++;
            }
        }
        return territoriosControlados >= 3; // Aproximação
    }
    
    // Missão: Controlar territorios em pelo menos 3 cores diferentes
    if (strstr(missao, "3 cores diferentes") != NULL) {
        // Para esta implementação simples, consideramos cumprida se tem muitos territórios
        int territoriosControlados = 0;
        for (int i = 0; i < tamanho; i++) {
            if (strcmp((mapa + i)->cor, corJogador) == 0) {
                territoriosControlados++;
            }
        }
        return territoriosControlados >= 4; // Aproximação
    }
    
    // Missão: Conquistar o territorio com maior numero inicial de tropas
    if (strstr(missao, "maior numero inicial") != NULL) {
        // Encontra o território com mais tropas atualmente
        int maxTropas = 0;
        int indiceMaior = -1;
        for (int i = 0; i < tamanho; i++) {
            if ((mapa + i)->tropas > maxTropas) {
                maxTropas = (mapa + i)->tropas;
                indiceMaior = i;
            }
        }
        if (indiceMaior >= 0) {
            return strcmp((mapa + indiceMaior)->cor, corJogador) == 0;
        }
    }
    
    // Missão não reconhecida ou não implementada
    return 0;
}

void executarTurnos(Territorio* territorios, int numTerritorios, Jogador* jogadores, int numJogadores) {
    char continuar;
    int turnoAtual = 0;
    int jogoTerminou = 0;
    
    printf("\n===============================================\n");
    printf("  SISTEMA DE TURNOS COM MISSOES ESTRATEGICAS\n");
    printf("===============================================\n");
    
    while (!jogoTerminou) {
        // Determina o jogador da vez
        Jogador* jogadorAtual = jogadores + (turnoAtual % numJogadores);
        
        // Verifica se o jogador ainda está ativo
        if (!jogadorAtual->ativo || jogadorAtual->venceu) {
            turnoAtual++;
            continue;
        }
        
        printf("\n>>> TURNO DE %s (%s) <<<\n", jogadorAtual->nome, jogadorAtual->cor);
        printf("Missao: %s\n", jogadorAtual->missao);
        
        // Exibe territórios disponíveis para escolha
        printf("\nTerritorios disponiveis:\n");
        for (int i = 0; i < numTerritorios; i++) {
            printf("%d. %s (%s) - %d tropas\n", 
                   i + 1, (territorios + i)->nome, 
                   (territorios + i)->cor, (territorios + i)->tropas);
        }
        
        // Escolha da ação do turno
        printf("\nEscolha sua acao:\n");
        printf("1. Atacar territorio\n");
        printf("2. Verificar progresso da missao\n");
        printf("3. Passar vez\n");
        printf("Opcao: ");
        
        int opcao;
        scanf("%d", &opcao);
        
        if (opcao == 1) {
            // Lógica de ataque
            int escolhaAtacante, escolhaDefensor;
            
            printf("\nEscolha o territorio ATACANTE (1-%d): ", numTerritorios);
            scanf("%d", &escolhaAtacante);
            escolhaAtacante--; // Converte para índice do array
            
            // Validação da escolha do atacante
            if (escolhaAtacante < 0 || escolhaAtacante >= numTerritorios) {
                printf("Escolha invalida! Perdeu o turno.\n");
                turnoAtual++;
                continue;
            }
            
            // Verifica se o território pertence ao jogador atual
            if (strcmp((territorios + escolhaAtacante)->cor, jogadorAtual->cor) != 0) {
                printf("Voce so pode atacar com seus proprios territorios! Perdeu o turno.\n");
                turnoAtual++;
                continue;
            }
            
            if ((territorios + escolhaAtacante)->tropas <= 1) {
                printf("Territorio sem tropas suficientes para atacar! (minimo: 2)\n");
                turnoAtual++;
                continue;
            }
            
            printf("Escolha o territorio DEFENSOR (1-%d): ", numTerritorios);
            scanf("%d", &escolhaDefensor);
            escolhaDefensor--; // Converte para índice do array
            
            // Validação da escolha do defensor
            if (escolhaDefensor < 0 || escolhaDefensor >= numTerritorios) {
                printf("Escolha invalida! Perdeu o turno.\n");
                turnoAtual++;
                continue;
            }
            
            if (escolhaAtacante == escolhaDefensor) {
                printf("Um territorio nao pode atacar a si mesmo! Perdeu o turno.\n");
                turnoAtual++;
                continue;
            }
            
            // Verifica se não está atacando território próprio
            if (strcmp((territorios + escolhaAtacante)->cor, 
                       (territorios + escolhaDefensor)->cor) == 0) {
                printf("Territorios da mesma cor nao podem se atacar! Perdeu o turno.\n");
                turnoAtual++;
                continue;
            }
            
            // Executa o ataque
            int houveConquista = atacar(territorios + escolhaAtacante, territorios + escolhaDefensor);
            
        } else if (opcao == 2) {
            // Verificação de progresso da missão
            int missaoCumprida = verificarMissao(jogadorAtual->missao, territorios, 
                                               numTerritorios, jogadorAtual->cor);
            if (missaoCumprida) {
                printf("\n*** PARABENS! %s CUMPRIU SUA MISSAO! ***\n", jogadorAtual->nome);
                printf("Missao cumprida: %s\n", jogadorAtual->missao);
                jogadorAtual->venceu = 1;
                jogoTerminou = 1;
                break;
            } else {
                printf("Missao ainda nao foi cumprida. Continue tentando!\n");
            }
            
        } else if (opcao == 3) {
            printf("%s passou a vez.\n", jogadorAtual->nome);
        } else {
            printf("Opcao invalida! Perdeu o turno.\n");
        }
        
        // Verifica automaticamente se algum jogador cumpriu sua missão após cada turno
        for (int i = 0; i < numJogadores; i++) {
            if ((jogadores + i)->ativo && !((jogadores + i)->venceu)) {
                int missaoCumprida = verificarMissao((jogadores + i)->missao, territorios, 
                                                   numTerritorios, (jogadores + i)->cor);
                if (missaoCumprida) {
                    printf("\n*** VITORIA AUTOMATICA! %s CUMPRIU SUA MISSAO! ***\n", 
                           (jogadores + i)->nome);
                    printf("Missao cumprida: %s\n", (jogadores + i)->missao);
                    (jogadores + i)->venceu = 1;
                    jogoTerminou = 1;
                    break;
                }
            }
        }
        
        if (!jogoTerminou) {
            printf("\nDeseja continuar o jogo? (s/n): ");
            scanf(" %c", &continuar);
            
            if (continuar == 'n' || continuar == 'N') {
                printf("Jogo encerrado pelo usuario.\n");
                break;
            }
        }
        
        turnoAtual++;
    }
    
    // Exibe resultado final
    if (jogoTerminou) {
        printf("\n===============================================\n");
        printf("  RESULTADO FINAL DO JOGO\n");
        printf("===============================================\n");
        for (int i = 0; i < numJogadores; i++) {
            if ((jogadores + i)->venceu) {
                printf("🏆 VENCEDOR: %s (%s)\n", (jogadores + i)->nome, (jogadores + i)->cor);
                printf("Missao cumprida: %s\n", (jogadores + i)->missao);
            }
        }
    }
}

void liberarMemoria(Territorio* territorios, Jogador* jogadores, int numJogadores) {
    // Libera a memória dos territórios
    if (territorios != NULL) {
        free(territorios);
        printf("Memoria dos territorios liberada com sucesso.\n");
    }
    
    // Libera a memória das missões dos jogadores
    if (jogadores != NULL) {
        for (int i = 0; i < numJogadores; i++) {
            if ((jogadores + i)->missao != NULL) {
                free((jogadores + i)->missao);
            }
        }
        // Libera o vetor de jogadores
        free(jogadores);
        printf("Memoria dos jogadores e missoes liberada com sucesso.\n");
    }
}
