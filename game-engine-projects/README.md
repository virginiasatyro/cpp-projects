# C++ Game Engine Projects

## [A* Path Finder](./src/a-path-finder/)

<img src="./images/astar-path-finder.gif" alt="A* Path Finder" align="left" hspace="16" width="20%">

This project implements an interactive A* pathfinding visualizer using `olcPixelGameEngine`, where a grid of nodes is searched in real time to find the shortest route from a green start node to a red goal node while avoiding white obstacles. The algorithm tracks local cost, heuristic distance, global estimated cost, visited nodes, and parent pointers, then draws the final route in yellow so you can see how the search explores the map and reconstructs the best path.

<br clear="all">

## Cellular Automata

### [Game of Life](./src/cellular-automata/game-of-life/)

<img src="./images/game-of-life.gif" alt="Game of Life" align="left" hspace="16" width="20%">

This program implements Conway’s Game of Life using the olcPixelGameEngine: it stores the grid as two 1D arrays (state for the current generation and output as a snapshot of the previous generation), initializes state randomly, then on each frame copies state into output, iterates over internal cells, counts the eight Moore neighbors for each cell, and applies the standard Life rules (a live cell survives with 2 or 3 neighbors, a dead cell becomes alive with exactly 3) to compute the next state; the code renders live cells in green and dead cells in black, updates all cells simultaneously via the double-buffer approach, and provides a simple pause control (SPACE) while using 1D indexing (index = y * width + x) for efficient access.

<br clear="all">

### [Langton's Ant](./src/cellular-automata/langtons-ant/)

<img src="./images/langton.gif" alt="Langton's Ant Animation" align="left" hspace="16" width="20%">

This program implements Langton's Ant cellular automaton using the olcPixelGameEngine: it stores the board as a 2D grid of cells (white or black) and tracks a single "ant" as a struct holding its position and facing direction (north, east, south, or west), starting at the center of the screen facing north on an all-white grid. Each frame it reads the color of the cell under the ant — on a black cell it turns 90° left and repaints the cell white, on a white cell it turns 90° right and repaints it black — then steps one cell forward in its new direction, wrapping around the screen edges so the grid behaves as a torus; it renders every cell in white or black and draws the ant in red on top, keeps a running iteration counter displayed in the top-right corner, and provides SPACE to pause and resume the simulation.

<br clear="all">

## [Matrix Rain](./src/matrix-rain/)

<img src="./images/matrix-rain.gif" alt="Matrix Rain" align="left" hspace="16" width="20%">

This program implements the well knwon Matrix Rain using the olcPixelGameEngine.

<br clear="all">

## Maze Generators

<img src="./images/maze-creator.gif" alt="Recursive Backtracking Maze Generator" align="left" hspace="16" width="20%">
<img src="./images/maze-creator-random-prim.gif" alt="Randomized Prim Maze Generator" align="left" hspace="16" width="20%">

These projects generate perfect mazes with two approaches: [Recursive Backtracking](./src/maze/maze-creator/) explores random unvisited neighbors and backtracks when it reaches a dead end, while [Randomized Prim](./src/maze/maze-creator-random-prim/) grows the maze outward from a frontier of neighboring cells. Both carve passages between cells, track visited state and open walls, and visualize the maze as it is built.

<br clear="all">

## Perlin Noise

<img src="./images/perlin-noise-1d.png" alt="Perlin Noise" align="left" hspace="16" width="20%">
<img src="./images/perlin-noise-2d-2.png" alt="Perlin Noise 2D" align="left" hspace="16" width="20%">

The [1D version](./src/perlin-noise/1d/) generates layered noise and draws it as a waveform, demonstrating interpolation, octaves, scaling, and reseeding; the [2D version](./src/perlin-noise/2d/) combines noise across both axes and renders it as a heat map or dithered image, producing smooth patterns useful for representing terrain, clouds, or other procedural textures.

<br clear="all">

## [Splines](./src/splines/)

<img src="./images/splines.gif" alt="Splines" align="left" hspace="16" width="20%">

This program implements an interactive Catmull-Rom spline visualizer that allows real-time manipulation of control points to generate smooth interpolating curves; it demonstrates the mathematical foundation of cubic splines by computing both the position and gradient (tangent vector) at any parameter value along the curve, which enables practical applications like camera paths, AI navigation, and smooth animations—the code supports both open and looped spline modes, renders the curve continuously by sampling at fine intervals, and includes an animated agent (marker) that follows the path while a blue line visualizes the instantaneous direction of travel based on the spline's derivative.

<br clear="all">

## [Starfield](./src/starfield/)

<img src="./images/starfiled-1.gif" alt="Starfield" align="left" hspace="16" width="20%">
<img src="./images/starfiled-3.gif" alt="Starfield " align="left" hspace="16" width="20%">

This project simulates a starfield moving toward the viewer using perspective projection, with each star's depth controlling its screen position, size, and color while short trails show its motion. The four versions progress from simple white stars to depth-based color gradients, with the latest version also letting you control star speed by moving the mouse horizontally; see the [Starfield README](./src/starfield/) for version details, all animations, and build instructions.

<br clear="all">

## [Television Crazy Pixels](./src/television-crazy-pixels/)

<img src="./images/television-crazy-pixels.gif" alt="Television Crazy Pixels" align="left" hspace="16" width="20%">

This program generates a TV static effect by continuously iterating through every pixel on the screen (256×240 resolution) each frame and drawing each one with a randomly generated RGB color value; since this happens at high speed (~60 FPS), the result is a flickering, colorful noise pattern that mimics old television snow, demonstrating fundamental concepts like the game loop architecture, direct pixel manipulation, real-time rendering, and random number generation in a graphics context.

<br clear="all">

## Webcam to Pixels

<img src="./images/web-cam-dither.png" alt="Webcam to Pixels" align="left" hspace="16" width="20%">
<img src="./images/web-cam-dither-colors.png" alt="Webcam to Pixels" align="left" hspace="16" width="20%">

These projects capture live video from a webcam and render it as a pixelated image using `olcPixelGameEngine`, with variations for [color pixels](./src/webcam-dither/webcam-to-pixels/), [grayscale](./src/webcam-dither/webcam-to-pixels-black-and-white/), [color dithering](./src/webcam-dither/dither-colors/), and [black-and-white dithering](./src/webcam-dither/dither/); together, they demonstrate webcam frame capture, pixel sampling, grayscale conversion, color palettes, and dithering patterns.

<br clear="all">
