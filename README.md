## Objetivo:

Esse é um projeto para treinar um bot a jogar o "Jogo da velha", iniciando assim os meus estudos de Machine Learning.

## Motivação:

Escolhi esse projeto, pois estava interessado em saber como uma inteligencia artificial funciona e como ela é treinada, mas eu queria começar construindo algo, então a minha motivação foi iniciar um projeto a partir de um precursor da ideia de Machine Learning.

## Funcionalidades:

O sistema já tem um bot treinado, então ele permite que uma pessoa jogue partidas de diferentes dificuldades contra o bot.

Existe tambem a possibilidade de fazer novos treinos.

## Tecnologia:

Tudo foi escrito em C++.

## Arquitetura

O projeto está dividido em três módulos principais, cada um com uma responsabilidade específica:

- **Game:**
  - Responsável pela implementação do jogo.
  - Gerencia o tabuleiro, as jogadas realizadas e as jogadas válidas.
  - Identifica os estados do jogo e verifica as condições de término de uma partida.
 
- **Agent:**
  - Responsável pela tomada de decisão do bot.
  - Utiliza uma estratégia epsilon-greedy, que determina se o agente realizará uma jogada aleatória, ou utilizará o conhecimento adquirido durante o treinamento.
  - O nível de aleatoriedade pode ser configurado para definir diferentes dificuldades durante as partidas.
  
- **Brain:**
  - Responsável pelo treinamento do bot.
  - Utiliza uma Q-table para armazenar os valores associados às possíveis ações em cada estado do jogo.
  - Atualiza esses valores durante o treinamento, utilizando recompensas e penalidades recebidas ao longo das partidas.
  - Armazena os estados do jogo que foram treinados e o conhecimento adquirido em cada um deles.
  - Fornece a melhor jogada conhecida para um determinado estado do jogo.
  - Permite salvar e carregar o conhecimento adquirido, possibilitando continuar treinamentos anteriores.
 
### Treinamento

O treinamento é realizado por meio de partidas entre duas instâncias do próprio agente.

Durante essas partidas, o agente recebe recompensas de acordo com os resultados obtidos e atualiza sua Q-table.

A taxa de aleatoriedade diminui progressivamente ao longo do treinamento, fazendo com que o agente passe gradualmente a utilizar mais o conhecimento adquirido.

### Arquivos principais

**main.cpp:** executa o treinamento do agente.
**jogar.cpp:** permite jogar contra o agente treinado, com diferentes níveis de dificuldade.
**Makefile:** automatiza a compilação dos executáveis de treinamento e de jogo.

## Método de Aprendizado

O agente utiliza Reinforcement Learning, com uma abordagem baseada em Q-Learning e uma Q-table para armazenar o conhecimento adquirido.

O treinamento acontece por meio de partidas entre duas instâncias do próprio agente.

### Q-Table

A Q-table armazena valores associados aos pares de estado e ação. Esses valores representam a estimativa de qualidade de realizar determinada jogada em um estado específico do jogo.

O tabuleiro é representado numericamente utilizando uma codificação em base 3, considerando as diferentes posições e o jogador da vez.

### Exploração e Explotação

O agente utiliza a estratégia **epsilon-greedy** para escolher suas jogadas:

- **Exploração:** realiza uma jogada aleatória, permitindo explorar novas possibilidades.
- **Explotação:** utiliza o conhecimento armazenado na Q-table para escolher uma das melhores jogadas conhecidas.

Durante o treinamento, o valor de epsilon diminui progressivamente, reduzindo a exploração e aumentando a utilização do conhecimento adquirido.

### Recompensas

Ao final de cada partida, o agente recebe recompensas de acordo com o resultado:

- Vitória: recompensa positiva de `+1.0`.
- Empate: recompensa negativa de `-0.13`.
- Derrota: não recebe recompensa direta nessa implementação.
- Os valores das recompensas podem ser alterados, esses foram uns dos que derem melhor resultado, onde o agent se arrisca mais pra vencer, uma vez que empatar pra ele não é uma boa escolha.

### Persistência do conhecimento

O conhecimento adquirido durante o treinamento é armazenado no arquivo `brain/knowledge.txt`, permitindo carregar os valores posteriormente sem precisar iniciar o treinamento novamente.

Alem de que ele guarda estados para jogos onde o agent inicia, e jogos onde o agent é o segundo a jogar


## Estrutura de Diretórios

.
├── agent/
│   ├── agent.h
│   └── agent.cpp
├── brain/
│   ├── brain.h
│   ├── brain.cpp
│   └── knowledge.txt
├── game/
│   ├── game.h
│   └── game.cpp
├── main.cpp
├── jogar.cpp
├── Makefile
└── README.md

- **agent/**: implementação do agente responsável pela escolha das jogadas.
- **brain/**: implementação do sistema de aprendizado e armazenamento do conhecimento adquirido.
- **game/**: implementação das regras e do funcionamento do jogo da velha.
- **main.cpp**: programa responsável por executar o treinamento.
- **jogar.cpp**: programa responsável por iniciar partidas contra o agente.
- **Makefile**: automatiza o processo de compilação.

## Instalação e Execução

### Pré-requisitos

- Compilador C++ com suporte ao C++17 (G++).
- GNU Make.

### Clonando o repositório

```bash
git clone URL_DO_REPOSITORIO
cd NOME_DO_REPOSITORIO
```

### Compilação

Para compilar os executáveis de treinamento e de jogo:

```bash
make
```

### Treinamento

Para iniciar o treinamento do agente:

```bash
make train
```

O agente realizará partidas contra si mesmo e atualizará seu conhecimento. Ao final do treinamento, os valores da Q-table serão salvos em `brain/knowledge.txt`.

### Jogando

Para iniciar uma partida contra o agente:

```bash
make run
```

O programa solicitará que o jogador escolha seu símbolo e o nível de dificuldade desejado.

### Limpeza

Para remover os arquivos gerados durante a compilação:

```bash
make clean
```
