# Perlin Noise

O ruído Perlin é uma técnica de geração procedural que produz variações suaves a partir de
valores aleatórios, interpolando as amostras para evitar mudanças bruscas. É muito usado para
terrenos, ondas, nuvens e texturas. Este diretório contém as versões 1D e 2D.

---

## Perlin Noise 1D

Gera uma linha ondulada suave: cada posição horizontal é calculada combinando várias oitavas da
semente aleatória com interpolação linear, e o valor resultante define a altura da linha.

**Controles**:

- `SPACE`: aumenta as oitavas (depois de 8, volta para 1)
- `S`: gera uma nova semente aleatória
- `UP` / `DOWN`: aumenta/diminui o `scalingBias`

![Perlin Noise 1D](../../images/perlin-noise-1d.png)

### Compilar e executar

```powershell
# a partir de src/
cd perlin-noise/1d
g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs -static -std=c++17
.\main.exe
```

---

## Perlin Noise 2D

Estende o ruído para duas dimensões, gerando um campo completo renderizado como heat map
colorido ou como imagem preto e branco com dithering 2x2.

**Controles**:

- `SPACE`: aumenta as oitavas (depois de 8, volta para 1)
- `S`: gera uma nova semente aleatória
- `UP` / `DOWN`: aumenta/diminui o `scalingBias`
- `C`: alterna entre heat map colorido e preto e branco

![Perlin Noise 2D](../../images/perlin-noise-2d.png)

### Compilar e executar

```powershell
# a partir de src/
cd perlin-noise/2d
g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs -static -std=c++17
.\main.exe
```
