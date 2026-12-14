# Starfield

Um efeito de campo estelar em perspectiva, feito em C++ com a [olcPixelGameEngine](https://github.com/OneLoneCoder/olcPixelGameEngine). As estrelas começam em posições aleatórias e avançam em direção à câmera. A posição anterior de cada estrela também é guardada para desenhar um rastro de movimento.

## Demonstrações

### Versão 0 — estrelas brancas e reinício na profundidade máxima

![Starfield versão 0](../../images/starfiled-0.gif)

### Versão 1 — brilho em escala de cinza

![Starfield versão 1](../../images/starfiled-1.gif)

### Versão 2 — cores graduadas pela profundidade

![Starfield versão 2](../../images/starfield-2.gif)

### Versão 3 — gradiente de cores, brilho e velocidade controlada pelo mouse

![Starfield versão 3](../../images/starfiled-3.gif)

## Como funciona

Cada estrela guarda as coordenadas `x` e `y`, a profundidade atual `z` e a profundidade anterior `pz`. A profundidade é usada para projetar a posição 3D na tela 2D: quando `z` diminui, a estrela parece se aproximar e se desloca para longe do centro. Uma linha entre a posição anterior e a atual cria o rastro.

As versões evoluem em etapas:

- **v0:** 2.500 estrelas brancas; ao chegar perto da câmera, cada estrela reaparece na profundidade máxima.
- **v1:** reinicia a profundidade aleatoriamente e aplica brilho em escala de cinza conforme a distância.
- **v2:** usa 6.000 estrelas e um gradiente de cores entre vermelho, laranja, branco e azul.
- **v3:** mantém 6.000 estrelas, ajusta o tamanho e o brilho com a profundidade e altera a velocidade pelo eixo horizontal do mouse (aproximadamente 50 a 400 unidades por segundo).

Nas versões v0 e v1, a velocidade é fixa em 450 unidades por segundo; na v2, é fixa em 400. Todas usam uma janela de 512 × 512 pixels.

## Compilar e executar

Pré-requisitos: g++ (por exemplo, MinGW-w64/MSYS2) e o arquivo `olcPixelGameEngine.h`, já incluído em `game-engine-projects/commonlib`.

No terminal MinGW64, escolha uma versão e entre na pasta dela. Por exemplo, para a versão 3:

```bash
cd game-engine-projects/src/starfield/starfield-v3
g++ -std=c++17 -O2 -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi
./main.exe
```

Para executar outra versão, troque `starfield-v3` por `starfield-v0`, `starfield-v1` ou `starfield-v2`. Os fontes incluem o cabeçalho da engine por caminho relativo; compile a partir da pasta da versão indicada.

## Estrutura

```text
starfield/
|-- starfield-v0/main.cpp
|-- starfield-v1/main.cpp
|-- starfield-v2/main.cpp
|-- starfield-v3/main.cpp
`-- README.md
```

As animações usadas neste README ficam em `game-engine-projects/images/`.
