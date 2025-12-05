# OpenGL Train Journey Simulation

A 2D computer graphics project built with **C++** and **OpenGL (GLUT)**. This application simulates a train journey across four distinct, animated environments, demonstrating various computer graphics techniques including hierarchical modeling, particle systems, and stencil buffer reflections.

##  Table of Contents

  - [About the Project](https://www.google.com/search?q=%23about-the-project)
  - [Scenes Overview](https://www.google.com/search?q=%23scenes-overview)
  - [Key Features](https://www.google.com/search?q=%23key-features)
  - [Controls & Interaction](https://www.google.com/search?q=%23controls--interaction)
  - [Installation & Setup](https://www.google.com/search?q=%23installation--setup)
  - [Screenshots](https://www.google.com/search?q=%23screenshots)

##  About the Project

This project renders a continuous narrative of a train traveling from a station, through the countryside, visiting a national landmark, and ending at a coastal region. It uses purely geometric primitives (points, lines, polygons) for rendering, avoiding external texture assets to demonstrate raw OpenGL drawing capabilities.

##  Scenes Overview

1.  **The Station (Morning):**
      * A detailed railway platform with a main building, clock tower, and signals.
      * **Effect:** Animated sunrise transitioning sky colors from dawn to day.
2.  **The Countryside (Rain & Wind):**
      * Rolling hills featuring both traditional Dutch windmills and modern wind turbines.
      * **Effect:** Dynamic weather system with falling rain, accumulating puddles, and swaying trees.
3.  **The Monument (The Taj Mahal):**
      * A geometric recreation of the Taj Mahal with a foreground garden and pond.
      * **Effect:** **Stencil Buffer Reflection** used to create a real-time mirror reflection of the monument in the water. Includes a particle-based fountain.
4.  **The Coast (Night/Lighthouse):**
      * A seaside view featuring a castle, moving ships, and a stone lighthouse.
      * **Effect:** Night mode with a rotating lighthouse beam and starry sky.

##  Key Features

  * **Hierarchical Animation:** Complex objects (like the train and windmills) are built using parent-child relationships, allowing wheels/blades to rotate while the object moves globally.
  * **Particle Systems:** Custom implementation for:
      * Smoke puffs from the train engine.
      * Water splashes in the fountain.
      * Raindrops.
  * **Day/Night Cycles:** Dynamic background rendering that shifts between day, dusk, and night color palettes.
  * **Reflections:** Implementation of `glStencilFunc` and `glStencilOp` to mask and render reflected geometry.

##  Controls & Interaction

### Scene Navigation

| Key | Action |
| :--- | :--- |
| `1` | Jump to **Scene 1** (Station) |
| `2` | Jump to **Scene 2** (Countryside) |
| `3` | Jump to **Scene 3** (Monument) |
| `4` | Jump to **Scene 4** (Coast) |

### Environment & Weather

| Key | Action |
| :--- | :--- |
| `D` | **Start Rain** (Scene 2) |
| `S` | **Stop Rain** (Scene 2) |
| `M` | Set time to **Day** |
| `H` | Set time to **Dusk/Sunset** |
| `N` | Set time to **Night** |
| `J` / `K` | Toggle Night mode (Scene 4 specifically) |

### Animation Toggles

| Key | Action |
| :--- | :--- |
| `Q` / `U` | Stop / Start **Windmills** |
| `A` / `W` | Stop / Start **Tree Swaying** |
| `P` | Toggle **Fountain** (Scene 3) |
| `B` | Toggle **Bird Movement** |
| `Y` / `Z` | Toggle **Boats/Ships** (Scene 4) |
| `C` / `V` | Move Clouds Left / Right |

### Mouse Controls

  * **Left Click (Scene 1):** Start the Sunrise animation.
  * **Left Click (Scene 3/4):** Toggle train movement or interact with specific objects (birds/fountain).
  * **Right Click:** Stop the train.

##  Installation & Setup

### Prerequisites

  * C++ Compiler (GCC, MinGW, or MSVC)
  * **FreeGLUT** or **GLUT** library installed.

### How to Run (Visual Studio)

1.  Create a new "Console Application" project.
2.  Install the `nupengl.core` NuGet package (or link GLUT manually).
3.  Copy the source code into your main `.cpp` file.
4.  Build and Run.

### How to Run (Linux/GCC)

```bash
g++ main.cpp -o train_journey -lGL -lGLU -lglut
./train_journey
```

-----
