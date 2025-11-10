# Sistema de Combate de Territórios - War com Missões Estratégicas
## Nível Mestre - Estruturas de Dados

### Descrição
Este programa implementa um sistema completo do jogo War com **missões estratégicas individuais**, elevando o código do nível Aventureiro para o nível Mestre. O sistema utiliza conceitos avançados de programação em C:

- **Missões estratégicas aleatórias** para cada jogador
- **Alocação dinâmica** de territórios e missões (malloc/calloc)
- **Modularização extensiva** com funções especializadas
- **Ponteiros** para manipulação de dados
- **Passagem por valor e referência**
- **Verificação automática** de condições de vitória
- **Sistema de turnos** entre múltiplos jogadores
- **Gerenciamento avançado de memória**

### Funcionalidades do Nível Mestre

#### 🎯 **Sistema de Missões Estratégicas**
- **8 missões predefinidas** em vetor de strings
- **Sorteio automático** de missões para cada jogador
- **Armazenamento dinâmico** das missões com malloc
- **Verificação inteligente** de cumprimento de objetivos

#### 👥 **Sistema Multijoagador**
- Suporte para **2-6 jogadores** simultâneos
- **Cores automáticas** atribuídas aos jogadores
- **Turnos alternados** entre os participantes
- **Verificação individual** de progresso das missões

#### 🏆 **Condições de Vitória Avançadas**
- **Verificação automática** ao final de cada turno
- **Múltiplos tipos de objetivos** estratégicos
- **Declaração imediata** do vencedor
- **Interface intuitiva** de acompanhamento

#### 💾 **Gerenciamento de Memória**
- **Alocação dinâmica** para jogadores e territórios
- **Liberação adequada** de todas as estruturas
- **Prevenção de vazamentos** de memória
- **Tratamento de erros** de alocação

### Estruturas de Dados

```c
// Estrutura do território (mantida do nível Aventureiro)
typedef struct {
    char nome[30];    // Nome do território
    char cor[10];     // Cor do exército controlador
    int tropas;       // Quantidade de tropas
} Territorio;

// Nova estrutura do jogador (nível Mestre)
typedef struct {
    char nome[20];    // Nome do jogador
    char cor[10];     // Cor do exército
    char* missao;     // Missão estratégica (alocada dinamicamente)
    int ativo;        // Flag de jogador ativo
    int venceu;       // Flag de vitória
} Jogador;
```

### Missões Estratégicas Disponíveis

1. **Conquista Territorial**: "Conquistar pelo menos 3 territórios consecutivos da mesma cor"
2. **Eliminação Total**: "Eliminar completamente todas as tropas da cor vermelha do mapa"
3. **Força Militar**: "Controlar territórios com pelo menos 100 tropas no total"
4. **Conquista Alfabética**: "Conquistar todos os territórios que começam com a letra 'A'"
5. **Domínio Regional**: "Ter pelo menos 5 territórios sob seu controle simultaneamente"
6. **Guerra de Atrito**: "Eliminar pelo menos 50 tropas inimigas em combates"
7. **Diversificação**: "Controlar territórios em pelo menos 3 cores diferentes"
8. **Supremacia**: "Conquistar o território com maior número inicial de tropas"

### Funções Implementadas - Nível Mestre

| Função | Descrição | Tipo de Passagem |
|--------|-----------|------------------|
| `alocarJogadores()` | Aloca memória para jogadores | Ponteiro de retorno |
| `cadastrarJogadores()` | Cadastra jogadores e atribui missões | Ponteiro por referência |
| `atribuirMissao()` | Sorteia missão aleatória com strcpy | Ponteiro por referência |
| `exibirMissao()` | Exibe missão do jogador | Ponteiro por valor |
| `verificarMissao()` | Verifica cumprimento da missão | Ponteiro por referência |
| `executarTurnos()` | Gerencia turnos e verifica vitória | Ponteiro por referência |
| `atacar()` | Simula combate (retorna resultado) | Ponteiro por referência |
| `liberarMemoria()` | Libera territórios e missões | Ponteiro por referência |

### Como Usar

#### 1. **Compilação**
```bash
gcc -o war_territorios war_territorios.c
```

#### 2. **Execução**
```bash
./war_territorios
```

#### 3. **Fluxo do Jogo**
1. **Definir quantidade** de jogadores (2-6)
2. **Definir quantidade** de territórios
3. **Cadastrar jogadores** (nomes automáticos para cores)
4. **Cadastrar territórios** (nome, cor, tropas)
5. **Visualizar missões** atribuídas a cada jogador
6. **Executar turnos** alternados entre jogadores
7. **Atacar territórios** ou verificar progresso
8. **Vitória automática** quando missão é cumprida

### Exemplo de Execução

```
===============================================
  SISTEMA DE COMBATE DE TERRITORIOS - WAR
   *** NIVEL MESTRE - MISSOES ESTRATEGICAS ***
===============================================

Quantos jogadores participarao? (2-6): 3
Quantos territorios deseja cadastrar? 5

>>> CADASTRO DE JOGADORES <<<
--- Jogador 1 ---
Nome do jogador: Alice
Cor atribuida: Vermelho
Missao atribuida com sucesso!

--- Jogador 2 ---
Nome do jogador: Bob
Cor atribuida: Azul
Missao atribuida com sucesso!

--- Jogador 3 ---
Nome do jogador: Carol
Cor atribuida: Verde
Missao atribuida com sucesso!

===============================================
  MISSOES ESTRATEGICAS DOS JOGADORES
===============================================
>>> Alice <<<
Missao: Conquistar pelo menos 3 territorios consecutivos da mesma cor
-----------------------------------------------

>>> Bob <<<
Missao: Controlar territorios com pelo menos 100 tropas no total
-----------------------------------------------

>>> Carol <<<
Missao: Eliminar completamente todas as tropas da cor vermelha do mapa
-----------------------------------------------

>>> TURNO DE Alice (Vermelho) <<<
Missao: Conquistar pelo menos 3 territorios consecutivos da mesma cor

Territorios disponiveis:
1. Brasil (Vermelho) - 50 tropas
2. Argentina (Azul) - 30 tropas
3. Chile (Verde) - 40 tropas
4. Peru (Vermelho) - 25 tropas
5. Uruguai (Azul) - 35 tropas

Escolha sua acao:
1. Atacar territorio
2. Verificar progresso da missao
3. Passar vez
Opcao: 1

Escolha o territorio ATACANTE (1-5): 1
Escolha o territorio DEFENSOR (1-5): 2

>>> SIMULACAO DE ATAQUE <<<
Atacante: Brasil (Vermelho) com 50 tropas
Defensor: Argentina (Azul) com 30 tropas

Rolagem dos dados:
Atacante rolou: 6
Defensor rolou: 3

*** ATACANTE VENCEU! ***
O territorio Argentina mudou de Azul para Vermelho!
```

### Requisitos Técnicos Atendidos

#### ✅ **Funcionalidades Obrigatórias**
- **Vetor de missões**: 8 descrições estratégicas predefinidas
- **Função atribuirMissao**: Sorteia e copia com strcpy
- **Alocação dinâmica**: malloc para missões dos jogadores
- **Função verificarMissao**: Avalia cumprimento de objetivos
- **Verificação de vitória**: Automática ao final de cada turno

#### ✅ **Requisitos Não Funcionais**
- **Modularização**: Funções especializadas e bem definidas
- **Uso de ponteiros**: Manipulação extensiva de ponteiros
- **Passagem por valor/referência**: Implementação correta
- **Interface intuitiva**: Exibição clara e verificação silenciosa

#### ✅ **Requisitos Técnicos Adicionais**
- **Bibliotecas**: stdio.h, stdlib.h, string.h, time.h
- **Números aleatórios**: srand(time(NULL)) implementado
- **Validações**: Ataques válidos e verificações completas
- **Liberação de memória**: free() para todas as alocações
- **Comentários**: Código documentado e explicado

### Evoluções do Nível Aventureiro para Mestre

| Aspecto | Nível Aventureiro | Nível Mestre |
|---------|------------------|--------------|
| **Objetivo** | Batalhas livres | Missões estratégicas específicas |
| **Jogadores** | Indefinido | Sistema multijoagador estruturado |
| **Vitória** | Manual/indefinida | Automática por cumprimento de missão |
| **Complexidade** | Ataques simples | Sistema de turnos com objetivos |
| **Memória** | Apenas territórios | Territórios + missões dinâmicas |
| **Interação** | Batalhas contínuas | Turnos organizados com múltiplas ações |
| **Estratégia** | Conquista livre | Objetivos específicos e variados |

### Principais Conceitos Aplicados

#### 1. **Alocação Dinâmica de Missões**
```c
(jogadores + i)->missao = (char*)malloc(TAM_MISSAO * sizeof(char));
```

#### 2. **Passagem por Referência (Verificação)**
```c
int verificarMissao(char* missao, Territorio* mapa, int tamanho, char* corJogador)
```

#### 3. **Passagem por Valor (Exibição)**
```c
void exibirMissao(char* nomeJogador, char* missao)
```

#### 4. **Sorteio e Cópia com strcpy**
```c
int indiceSorteado = rand() % totalMissoes;
strcpy(destino, missoes[indiceSorteado]);
```

#### 5. **Liberação Completa de Memória**
```c
// Libera missões individuais
for (int i = 0; i < numJogadores; i++) {
    if ((jogadores + i)->missao != NULL) {
        free((jogadores + i)->missao);
    }
}
// Libera vetor de jogadores
free(jogadores);
```

### Arquitetura do Sistema

```
📁 Sistema War Nível Mestre
├── 🎯 Missões Estratégicas (8 tipos)
├── 👥 Sistema Multijoagador (2-6 jogadores)
├── 🗺️ Territórios Dinâmicos (quantidade variável)
├── ⚔️ Sistema de Combate (com retorno de resultado)
├── 🏆 Verificação de Vitória (automática por turno)
└── 💾 Gerenciamento de Memória (completo)
```

### Autor
**Mateus**  
*Disciplina: Estruturas de Dados - Nível Mestre*  
*Data: 10/11/2025*

### Considerações Finais

O **Sistema War Nível Mestre** representa uma evolução significativa do nível Aventureiro, introduzindo conceitos fundamentais de:

- **Gestão de missões estratégicas** com objetivos específicos
- **Programação modular** com funções bem definidas  
- **Alocação dinâmica** para estruturas complexas
- **Algoritmos de verificação** inteligentes
- **Interface de usuário** intuitiva e organizada

Este projeto consolida conhecimentos de **ponteiros**, **alocação dinâmica**, **modularização** e **gerenciamento de memória**, preparando para desafios ainda mais complexos em estruturas de dados avançadas.