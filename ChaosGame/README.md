# Chaos Game

A CISP 400 SFML 2.x project
## Ubuntu

Open a terminal in the ChaosGame folder and run `make`, then `make run`.
The school Ubuntu VM already has SFML installed. On a separate Ubuntu machine, the build requires a C++17 compiler, Make, and the SFML 2.x development libraries.

## Windows

Add `code/ChaosGame.cpp` to a separate Visual Studio C++ project. Use Debug | x64 and the same SFML 2.6.1 include and library paths you used for Timber. Link `sfml-graphics-d.lib`, `sfml-window-d.lib`, and `sfml-system-d.lib`. Copy the SFML DLLs next to the built executable. In project properties, set Debugging > Working Directory to the ChaosGame folder (the one containing `fonts`).

## Controls

- Left-click three vertices, then left-click a starting point. A starting point outside the triangle is allowed.
- Press 4–9 for those vertex counts, 0 for 10, or 3 to return to the triangle. Click vertices in perimeter order for the clearest polygon examples.
- Press R to start over in the current mode or Escape to quit.

The triangle advances halfway from the current point toward a randomly selected vertex. The other modes use the supplied ratios and exclude the previously chosen vertex from the next random selection. The program adds up to 2,000 points per frame, stops after storing 150,000 positions including the seed, and redraws the vector every frame.

The bundled DejaVu Sans font is distributed under the terms in `fonts/DejaVu-LICENSE.txt`.
