# ﻿Fractal Viewer
A fractal viewer implemented in C++ using Raylib library.

## Description
Currently, the application supports viewing a simulation for the subsequent iterations of the Mandelbrot set.

The Mandelbrot set is a two-dimensional complex plane, described by the recursive equation:
```math
z_{k+1} = (z_k)^2 + c
```
where:
- $z_0 = 0$,
- $c$ represents the coordinates of the pixel on the complex plane ($c = x + yi$).

Each point is coloured according to the iteration number at which its value $z_k$ diverges to infinity:
```math
|z_k| > 2
```

## Requirements
- C++17 compiler,
- [Raylib](https://www.raylib.com/) library installed.

## How to run
Clone the repository
```bash
git clone https://github.com/sz-musialik/Fractal-Viewer.git
cd fractal-viewer
make run
```
