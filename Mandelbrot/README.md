# Mandelbrot Explorer

An interactive C++ and SFML 2 program that plots the Mandelbrot set. It starts at the origin and spans four units on each axis.

## Build on Linux

If your Ubuntu 22.04 lab VM already builds SFML projects, open a terminal in this folder and run:

```bash
make
make run
```

If the SFML headers or fonts are missing on Ubuntu 22.04, install them first:

```bash
sudo apt install g++ make libsfml-dev fonts-dejavu-core
```

The project uses C++20 and SFML **2.x**. On Linux systems that package SFML 3 by default, use a separate SFML 2 SDK and pass its include and library directories to Make:

```bash
make CPPFLAGS="-I/path/to/SFML-2/include" LDFLAGS="-L/path/to/SFML-2/lib"
LD_LIBRARY_PATH="/path/to/SFML-2/lib" make run
```

## Controls

| Input | Result |
| --- | --- |
| Move the mouse over the plot | Show the cursor's real and imaginary coordinates |
| Left-click the plot | Center on the clicked point and halve the viewed width |
| Right-click the plot | Center on the clicked point and double the viewed width |
| Click the input box, press Ctrl+A, and type `-0.75 0.1 0.4` | Enter a real center, imaginary center, and width |
| Click **Next** or press **Enter** in the input box | Apply the typed view |
| Enter `0 0 4` and apply it | Restore the starting view |
| Esc | Close the window |

The program treats each pixel as a complex number `c`. It starts at `z = 0` and repeats `z = z*z + c` up to 64 times. It colors a pixel by the first step on which the squared magnitude exceeds four. Pixels that reach the iteration limit without escaping are black. Some points shown in black can escape after the cutoff.

`main.cpp` handles the window, input, and frame loop. `ComplexPlane.h` declares the drawable and its state. `ComplexPlane.cpp` maps pixels to complex coordinates, computes escape counts in parallel, and fills the vertex colors.
