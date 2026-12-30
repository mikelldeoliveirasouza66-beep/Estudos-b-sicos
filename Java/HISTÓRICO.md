# Sistema RPG em Java

Projeto desenvolvido em Java com o objetivo de praticar lógica de programação, estruturas condicionais, estruturas de repetição, métodos, números aleatórios e interação com o usuário pelo terminal.

O sistema consiste em um combate por turnos entre um jogador e um monstro, utilizando um sistema de dados de 20 faces (D20).

## Versão 1

### Funcionalidades implementadas

- Sistema de combate por turnos.
- Sistema de vida para o jogador e o monstro.
- Rolagem de dados de 20 faces.
- Sistema de dano baseado no resultado do dado.
- Sistema de acertos críticos.
- Sistema de falhas críticas.
- Contador de turnos.
- Verificação de vitória e derrota.
- Exibição da vida dos combatentes ao final de cada turno.

### Sistema de dano

| Resultado do dado | Efeito |
|--------------------|--------|
| 20 | Acerto crítico (-35 HP) |
| 16 a 19 | Acerto básico (-15 HP) |
| 12 a 15 | Acerto fraco (-10 HP) |
| 2 a 11 | Ataque errado |
| 1 | Falha crítica (-50 HP do atacante) |

### Estrutura do código

A lógica do sistema foi concentrada no método `main`, utilizando estruturas condicionais e de repetição.

---

## Versão 2

A segunda versão do projeto apresenta melhorias na organização do código e novas mecânicas de combate, permitindo maior interação e estratégia durante os turnos.

### Novas funcionalidades

- Implementação de um menu de ações.
- Sistema de ataque com rolagem de precisão e dano.
- Sistema de desvio.
- Sistema de cura por meio de poções.
- Implementação de métodos.
- Utilização da estrutura `switch`.
- Verificação de opções inválidas.
- Limitação da quantidade de poções.
- Limitação da vida máxima do jogador.

### Menu de ações

- [1] Atacar
- [2] Desviar
- [3] Se curar

### Sistema de ataque

O ataque do jogador passou a utilizar duas rolagens de dados.

**Primeira rolagem — Precisão:**

| Resultado | Efeito |
|-----------|--------|
| 10 a 20 | Ataque bem-sucedido |
| 2 a 9 | Ataque errado |
| 1 | Falha crítica (-50 HP) |

**Segunda rolagem — Dano:**

| Resultado | Efeito |
|-----------|--------|
| 20 | Acerto crítico (-35 HP) |
| 16 a 19 | Acerto básico (-15 HP) |
| 12 a 15 | Acerto fraco (-10 HP) |
| 1 a 11 | Golpe de raspão (-5 HP) |

### Sistema de desvio

O jogador pode utilizar seu turno para tentar desviar do ataque do monstro.

| Resultado | Efeito |
|-----------|--------|
| 14 a 20 | Desvio bem-sucedido |
| 1 a 13 | Falha no desvio |

Em caso de sucesso, o ataque do monstro é evitado completamente.

### Sistema de cura

- O jogador inicia com 5 poções de cura.
- Cada poção recupera 15 HP.
- A vida máxima do jogador é de 100 HP.
- A cura não pode ser utilizada quando a vida está cheia.
- A cura não pode ser utilizada quando as poções acabam.
- O jogador pode confirmar ou cancelar a utilização da poção.
- Após utilizar uma poção, o monstro realiza seu ataque.

### Métodos implementados

| Método | Responsabilidade |
|--------|-------------------|
| `menu()` | Exibir o menu de ações |
| `jogador()` | Controlar o ataque do jogador |
| `monstro(int desviar)` | Controlar o ataque do monstro |
| `desviar()` | Realizar a tentativa de desvio |
| `curar()` | Controlar a utilização das poções |
| `main()` | Gerenciar o fluxo principal do jogo |

### Melhorias na estrutura do código

- Separação de responsabilidades por meio de métodos.
- Redução da concentração de lógica no método `main`.
- Melhor organização do fluxo de execução.
- Utilização de retornos para controlar determinadas ações.
- Maior facilidade para manutenção e futuras implementações.

---

## Tecnologias utilizadas

- Java
- Scanner
- Math.random()
- Estruturas condicionais
- Estruturas de repetição
- Métodos
- Switch-case
- Variáveis estáticas

## Objetivo do projeto

Praticar e consolidar os conhecimentos adquiridos durante os estudos de lógica de programação e Java, desenvolvendo progressivamente novas funcionalidades e melhorando a estrutura do código.

## Melhorias futuras

- [ ] Reduzir a duplicação de código entre os ataques.
- [ ] Implementar validação de entradas do usuário.
- [ ] Refatorar o sistema utilizando Programação Orientada a Objetos (POO).
- [ ] Criar classes para o jogador, o monstro e a batalha.
- [ ] Implementar novos tipos de ataques e habilidades.
- [ ] Adicionar diferentes tipos de monstros.
