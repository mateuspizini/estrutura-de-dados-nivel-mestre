# Como Jogar - War Nível Mestre

## Compilação e Execução
```bash
gcc -o war_territorios war_territorios.c
./war_territorios
```

## Fluxo do Jogo

### 1. Configuração Inicial
- Digite o número de jogadores (2-6)
- Digite o número de territórios
- Cadastre cada jogador (nome será solicitado, cor atribuída automaticamente)
- Cadastre cada território (nome, cor inicial, tropas)

### 2. Missões
Cada jogador recebe uma missão aleatória:
- **Conquista territorial**: 3+ territórios consecutivos
- **Eliminação**: eliminar cor específica 
- **Força militar**: 100+ tropas totais
- **Conquista alfabética**: territórios com letra 'A'
- **Domínio regional**: 5+ territórios
- **Guerra de atrito**: eliminar tropas inimigas
- **Diversificação**: 3+ cores diferentes
- **Supremacia**: território com mais tropas

### 3. Sistema de Turnos
Cada jogador no seu turno pode:
1. **Atacar território** - escolher atacante e defensor
2. **Verificar progresso** - ver se cumpriu a missão
3. **Passar vez** - pular o turno

### 4. Regras de Ataque
- Só pode atacar com territórios próprios
- Atacante precisa ter 2+ tropas
- Não pode atacar território da mesma cor
- Dados decidem o resultado (1-6)
- Vitória = transfere território + metade das tropas
- Derrota = perde 1 tropa

### 5. Vitória
- Automática quando cumprir a missão
- Verificação ao final de cada turno
- Declaração imediata do vencedor

## Exemplo de Jogo Rápido
- 2 jogadores, 4 territórios
- Cada jogador com 2 territórios iniciais
- Atacar territórios inimigos
- Verificar progresso da missão
- Primeiro a cumprir a missão vence!

## Dicas Estratégicas
- Leia sua missão com atenção
- Planeje ataques baseados no objetivo
- Use "Verificar progresso" regularmente
- Observe as tropas antes de atacar
- Mantenha territórios com tropas suficientes

Boa sorte, comandante! 🎯⚔️