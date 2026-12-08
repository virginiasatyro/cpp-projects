# Langton's Ant — Autômato Celular Bidimensional

## Visão Geral

Este projeto implementa a **Formiga de Langton** (Langton's Ant), um autômato celular
bidimensional definido por regras extremamente simples: uma "formiga" caminha sobre uma grade
de células coloridas e, a cada passo, vira 90° para a esquerda ou para a direita, inverte a cor
da célula onde está e avança uma posição.

Apesar da simplicidade, o comportamento emergente é surpreendente: de um estado totalmente
branco, a formiga produz padrões simétricos, depois entra em um regime caótico por milhares de
passos e, por fim, constrói uma "estrada" diagonal que se repete indefinidamente.

## O Que É a Formiga de Langton?

A Formiga de Langton é um tipo de **turmite** (de "Turing machine + mite/termite"), uma máquina
de Turing que se move sobre uma grade bidimensional. Ela é composta por:

1. **Grade (Grid)**: Uma matriz de células, cada uma com uma cor (aqui: branca ou preta).
2. **Formiga (Ant)**: Uma entidade com posição `(x, y)` e direção (Norte, Leste, Sul ou Oeste).
3. **Regras Locais**: Dependendo da cor da célula atual, a formiga vira para um lado ou outro.
4. **Tempo Discreto**: A cada passo, a formiga vira, inverte a cor da célula e se move.

Assim como o Jogo da Vida de Conway, a Formiga de Langton demonstra **emergência**: regras locais
simples gerando comportamento global complexo.

## História: Como a Formiga Surgiu

### Contexto Histórico

A Formiga de Langton foi criada em **1986** pelo cientista da computação **Chris Langton**,
durante seus estudos sobre **vida artificial** (artificial life) e sistemas emergentes, no
Instituto Santa Fe.

### Motivação

Langton buscava exemplos simples de como a complexidade pode emergir de regras triviais, sem
nenhuma instrução "inteligente" embutida. A formiga foi um dos primeiros experimentos desse tipo
a ganhar popularidade, junto com o Jogo da Vida.

### Descoberta Surpreendente

Ninguém esperava que uma única formiga com duas regras gerasse tanto comportamento:

- **~500 primeiros passos**: padrões simples e simétricos.
- **~10.000 passos**: regime caótico, sem padrão óbvio.
- **Depois disso**: a formiga "se organiza" e constrói uma **estrada diagonal** (highway),
  repetindo um ciclo de 104 passos indefinidamente.

Em 2000, Gajardo, Moreira e Goles provaram que a Formiga de Langton é **computacionalmente
universal**: ela pode simular qualquer máquina de Turing.

## As Regras da Formiga de Langton

A formiga começa em uma célula qualquer, com uma direção inicial. A cada passo:

### Regra 1: Célula Preta
- Vira **90° à esquerda**.
- Inverte a cor da célula para **branca**.
- Avança **uma** posição.

### Regra 2: Célula Branca
- Vira **90° à direita**.
- Inverte a cor da célula para **preta**.
- Avança **uma** posição.

Nesta implementação, a formiga começa no **centro da tela**, virada para o **Norte**, e a grade
começa **toda branca**.

## Algoritmo

```
1. Inicialize a grade toda branca e a formiga no centro, virada para o Norte
2. Para cada passo (frame):
   a. Leia a cor da célula atual (grid[ant.y][ant.x])
   b. Se preta: vire à esquerda e pinte de branco
      Se branca: vire à direita e pinte de preto
   c. Avance uma posição na direção atual
   d. Aplique "wraparound" (a grade é toroidal: as bordas se conectam)
   e. Incremente o contador de iterações
   f. Desenhe todas as células e a formiga por cima
```

O contador de iterações é exibido no **canto superior direito** da tela, para acompanhar a
evolução da simulação.

## Estrutura do Projeto

```text
langtons-ant/
|-- main.cpp
|-- main.exe
`-- README.md
```

Arquivo principal:

- [main.cpp](/c:/Users/vivi_/github/cpp-projects/game-engine-projects/src/cellular-automata/langtons-ant/main.cpp)

## Compilação

### Pré-requisitos

- Compilador: `g++` (MSYS2/MinGW-w64 no Windows)
- C++17 ou superior
- olcPixelGameEngine (em `../../../commonlib/olcPixelGameEngine.h`)

### Comando de Compilação

No diretório `game-engine-projects/src/cellular-automata/langtons-ant`:

```powershell
g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs -static -std=c++17
```

## Execução

```powershell
.\main.exe
```

Uma janela abrirá com a simulação:

- **Branco**: célula branca
- **Preto**: célula preta
- **Vermelho**: a formiga
- **Espaço**: pausa/retoma a simulação
- **Iterations (canto superior direito)**: número de passos já executados

## Teste e Experimentação

### 1. Posição Inicial da Formiga

A formiga começa no centro. Experimente começar em outros pontos:

```cpp
ant = {0, 0, Direction::North};                              // canto superior esquerdo
ant = {ScreenWidth() - 1, ScreenHeight() - 1, Direction::South}; // canto inferior direito
```

Resultado: como a grade é toroidal, o padrão final (a "estrada") é o mesmo, mas o trajeto muda.

### 2. Direção Inicial

Altere a direção inicial da formiga:

```cpp
ant = {ScreenWidth() / 2, ScreenHeight() / 2, Direction::East};
```

Resultado: rotaciona os padrões iniciais; a estrada final se orienta em outra diagonal.

### 3. Grade Não Branca

Comece com a grade preenchida de forma diferente para observar como as regras reagem:

```cpp
grid.assign(ScreenHeight(), std::vector<Cell>(ScreenWidth(), Cell::Black));
```

Resultado: padrões de "limpeza" e reorganização completamente diferentes.

### 4. Múltiplas Formigas

Adicione mais formigas ao mesmo tempo, cada uma seguindo as mesmas regras:

```cpp
std::vector<Ant> ants;
ants.push_back({ScreenWidth() / 2, ScreenHeight() / 2, Direction::North});
ants.push_back({ScreenWidth() / 2 + 1, ScreenHeight() / 2, Direction::South});
```

Resultado: as formigas interagem entre si, criando padrões inéditos.

### 5. Formiga Multi-Cores (Extensão de Turmites)

As formigas de Langton podem ser generalizadas para **N cores**, definindo uma sequência de
"virar à direita (R) / virar à esquerda (L)" para cada cor. A formiga clássica é a sequência `RL`
(duas cores). Com mais cores, os padrões tornam-se ainda mais ricos:

```cpp
// Exemplo: 4 cores com sequência "LLRR"
enum class Cell { Color0, Color1, Color2, Color3 };
// Ao pisar em cada cor, vire e avance conforme a sequência desejada.
```

### 6. Velocidade da Simulação

O código atual dorme `50 ms` por frame:

```cpp
std::this_thread::sleep_for(std::chrono::milliseconds(50));
```

Diminua o valor para acelerar (ou remova para ver a estrada se formando rapidamente):

```cpp
std::this_thread::sleep_for(std::chrono::milliseconds(10));
```

### 7. Borda com ou sem Wraparound

A implementação atual usa grade toroidal (as bordas se conectam). Para observar a formiga "caindo"
da grade, remova o wraparound e desenhe apenas o que estiver dentro dos limites:

```cpp
// Sem wrap: permita que ant.x/ant.y saiam da grade, mas desenhe somente células válidas.
```

Resultado: a formiga sai da tela e o padrão deixa de ser periódico.

## Conceitos Matemáticos e Computacionais

### Emergência

A Formiga de Langton é um dos exemplos mais didáticos de **emergência**: nenhuma regra fala em
"construir uma estrada", mas a estrada surge espontaneamente após milhares de passos. O todo é
mais do que a soma das partes.

### Universalidade Computacional

Em 2000, foi provado que a Formiga de Langton é **Turing-completa**. Em princípio, ela pode
simular qualquer computador, mostrando que um sistema com duas regras locais pode carregar a
mesma potência computacional de uma máquina de Turing.

### Ordem e Caos

O comportamento da formiga ilustra uma transição entre regimes:

- **Ordem**: padrões simétricos iniciais.
- **Caos**: milhares de passos aparentemente aleatórios.
- **Estrutura**: a estrada diagonal periódica.

Essa alternância é um tema recorrente no estudo de sistemas complexos.

## Referências

- **Wikipedia - Langton's Ant**: https://en.wikipedia.org/wiki/Langton%27s_ant
- **Wikipedia - Turmite**: https://en.wikipedia.org/wiki/Turmite

## Possíveis Extensões

1. **Múltiplas formigas**: simular várias formigas interagindo na mesma grade.
2. **Formiga multi-cores**: generalizar as regras para N cores (turmites).
3. **Controle de velocidade**: acelerar/desacelerar a simulação com teclas.
4. **Desenho interativo**: permitir pintar células com o mouse.
5. **Modo passo a passo**: avançar a simulação manualmente, um passo por vez.
6. **Regra configurável**: deixar o usuário escolher a sequência R/L das cores.
7. **Exportação**: salvar o estado da grade em um arquivo de imagem.

## Conclusão

A Formiga de Langton mostra como regras mínimas podem gerar comportamento complexo, caótico e,
eventualmente, auto-organizado. É um experimento clássico para entender emergência, autômatos
celulares e os fundamentos da vida artificial.

---

**Autor**: Baseado em Langton's Ant (1986) de Chris Langton  
**Implementação**: olcPixelGameEngine  
**Propósito**: Educacional — aprender sobre autômatos celulares, emergência e universalidade computacional  
**Dificuldade**: Iniciante (conceito) a Intermediário (extensões)
