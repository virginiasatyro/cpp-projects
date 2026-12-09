# Geradores de Labirintos

Este diretório reúne duas implementações de geração de labirintos perfeitos (sem loops, com um
único caminho entre quaisquer duas células) usando `olcPixelGameEngine`.

- **Maze Creator** — algoritmo de Recursive Backtracking (DFS com backtracking).
- **Maze Creator Random Prim** — algoritmo de Randomized Prim (método da fronteira).

---

## Maze Creator (Recursive Backtracking)

Começa em uma célula aleatória e, a cada passo, escolhe um vizinho ainda não visitado, abre um
caminho até ele, marca-o como visitado e empilha a posição. Quando não há vizinhos disponíveis,
faz backtracking desempilhando até encontrar uma célula com vizinhos livres. O processo se repete
até todas as células serem visitadas.

**Visualização**: branco = visitado, azul = não visitado, verde = célula atual.

![Maze Generator Animation](../../images/maze-creator.gif)

### Compilar e executar

```powershell
# a partir de src/
cd maze/maze-creator
g++ -std=c++17 -O2 -I../../../commonlib -o maze.exe main.cpp -lgdi32 -lgdiplus -lopengl32 -luser32 -lShlwapi -ldwmapi
.\maze.exe
```

---

## Maze Creator Random Prim (Randomized Prim)

Começa em uma célula aleatória marcada como visitada e adiciona seus vizinhos a uma lista de
"fronteira". Repetidamente escolhe uma célula aleatória da fronteira, conecta-a a um vizinho já
visitado, marca-a como visitada e adiciona os novos vizinhos à fronteira — até a lista esvaziar.

![Maze Generator Animation](../../images/maze-creator-random-prim.gif)

### Compilar e executar

```powershell
# a partir de src/
cd maze/maze-creator-random-prim
g++ -std=c++17 -O2 -I..\..\..\commonlib -o maze.exe main.cpp -lgdi32 -lgdiplus -lopengl32 -luser32 -lShlwapi -ldwmapi
.\maze.exe
```

---

Para mais detalhes (bitwise flags, complexidade, extensões), veja os READMEs em cada subpasta.
