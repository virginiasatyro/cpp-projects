# Autômatos Celulares

Um autômato celular é um modelo computacional formado por uma grade de células, cada uma em um
estado, que evolui em passos discretos a partir de regras locais. Este diretório reúne duas das
implementações mais clássicas desse conceito:

- **Game of Life** — autômato celular de John Conway (1970).
- **Langton's Ant** — uma "turmite" de Chris Langton (1986).

---

## Game of Life

O Jogo da Vida simula a evolução de uma população de células em uma grade 2D. Cada célula pode
estar **viva** ou **morta**, e o próximo estado é calculado a partir dos 8 vizinhos:

1. **Subpopulação**: uma célula viva com menos de 2 vizinhos vivos morre.
2. **Sobrevivência**: uma célula viva com 2 ou 3 vizinhos vivos sobrevive.
3. **Superpopulação**: uma célula viva com mais de 3 vizinhos vivos morre.
4. **Reprodução**: uma célula morta com exatamente 3 vizinhos vivos nasce.

**Controles**: `SPACE` pausa/retoma a simulação.

![Game of Life](../../images/game-of-life.gif)

### Compilar e executar

```powershell
# a partir de src/
cd cellular-automata/game-of-life
g++ -std=c++17 -O2 -I../../../commonlib -o life.exe main.cpp -lgdi32 -lgdiplus -lopengl32 -luser32 -lShlwapi -ldwmapi
.\life.exe
```

---

## Langton's Ant

A Formiga de Langton é uma formiga virtual que caminha sobre uma grade de células brancas e
pretas. A cada passo:

1. Em uma célula **preta**: vira 90° à esquerda e pinta a célula de **branco**.
2. Em uma célula **branca**: vira 90° à direita e pinta a célula de **preto**.
3. Avança uma posição na nova direção.

A formiga começa no centro, virada para o Norte, e a grade começa toda branca. De regras tão
simples emergem padrões simétricos, depois um regime caótico e, por fim, uma "estrada" diagonal.

**Controles**: `SPACE` pausa/retoma a simulação. O contador de iterações aparece no canto
superior direito.

![Langton's Ant](../../images/langton.gif)

### Compilar e executar

```powershell
# a partir de src/
cd cellular-automata/langtons-ant
g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs -static -std=c++17
.\main.exe
```

---

Para detalhes completos (história, experimentação e conceitos), veja os READMEs em cada
subpasta.
