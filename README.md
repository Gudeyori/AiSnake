# 🐍 AI Snake – Pathfinding Visualizer

A grid-based pathfinding visualizer built using **C++** and the **raylib** graphics library. This project was developed as a student programming project to explore the pathfinding behind an AI-controlled Snake, comparing **Breadth-First Search (BFS)** and **Depth-First Search (DFS)** on a randomly generated grid.

## 🎮 Overview

A random grid is generated with obstacles, a start node (**S**), and an end node (**E**). Run BFS or DFS to search for a path from start to end and watch the result animate across the grid, one node at a time.

<img width="1590" height="785" alt="PathingBoi" src="https://github.com/user-attachments/assets/4b7998a8-4496-4571-adb7-0f236e3d4f3c" />

Each node visited by the search displays its step count, so you can see how each algorithm explores the grid differently.

## ✨ Features

- **Random Grid Generation:** A 40x20 grid where about 30% of the nodes are blocked by obstacles.
- **Random Start and End:** The start (blue) and end (green) nodes are placed on random open nodes.
- **Breadth-First Search (BFS):** Finds the shortest path from start to end, drawn in pink.
- **Depth-First Search (DFS):** Finds a path by exploring as deep as possible first, drawn in yellow.
- **Animated Path:** The found path is drawn node by node and loops continuously.
- **Step Counter:** Every visited node shows how many steps it is from the start.
- **New Grid:** Generate a fresh layout with new obstacles and endpoints at any time.

## 🕹️ Controls

| Key | Action |
|:---:|---|
| `B` | Run BFS (pink path) |
| `D` | Run DFS (yellow path) |
| `R` | Generate a new grid |
| `ESC` | Close Program |

## 🛠️ Built With

- **C++** – Core programming language.
- **[raylib](https://www.raylib.com/)** – Graphics, keyboard input, drawing, and window management.
- **Standard C++ Library** – Uses `std::vector`, `std::queue`, `std::stack`, `std::string`, and `std::reverse`.

## 📂 Project Structure

The project is organized around an `AiSnake` class that handles the grid, search algorithms, and rendering, and a `Node` struct that represents each cell in the grid.

```text
AiSnake/
│
├── SnakeGame.slnx        # Visual Studio solution
└── Snake/
    ├── AiSnake.h         # AiSnake class, grid settings, and function declarations
    ├── AiSnake.cpp       # Game loop, grid generation, BFS, DFS, and path animation
    ├── Node.h            # Node struct (position, state, parent, step count)
    ├── Node.cpp          # Node drawing
    ├── main.cpp          # Program entry point
    └── packages.config   # NuGet package config (raylib)
```

## 🚀 Getting Started

### Prerequisites

Before running the project, make sure you have:

- A C++ compiler (GCC, Clang, or MSVC) with C++20 support.
- [raylib](https://www.raylib.com/) installed and configured.
- A development environment such as Visual Studio, VS Code, or CLion.

> **Note:** The project is set up for Visual Studio and pulls in raylib through NuGet (`packages.config`), so opening the solution in Visual Studio should restore it automatically.

### Installation

1. Clone the repository:

   ```bash
   git clone https://github.com/Gudeyori/AiSnake.git
   ```

2. Navigate into the project directory:

   ```bash
   cd AiSnake
   ```

3. Open `SnakeGame.slnx` in Visual Studio (or configure raylib in your own development environment).

4. Build the project.

5. Run the compiled executable.

> **Note:** Compilation commands depend on your operating system and how raylib is installed.

## ⚙️ How It Works

The program is built around an `AiSnake` class, which manages the grid, the search algorithms, and the path animation.

### Grid Generation

The `Start()` function builds a 2D vector of `Node` objects (20 rows by 40 columns, each 40 pixels wide). It then blocks about 30% of the nodes at random and places the start and end nodes on random unblocked tiles.

### Neighbors

`GetNeighbors()` returns the nodes directly above, below, left, and right of a node, as long as they are inside the grid. Blocked and already-visited neighbors are skipped by the search.

### Breadth-First Search (BFS)

BFS uses a **queue** to explore the grid level by level, outward from the start node. Because it checks every node at one distance before moving further away, the first path it finds to the end node is always the **shortest** one.

### Depth-First Search (DFS)

DFS uses a **stack** to follow one direction as far as possible before backtracking. It will find a path if one exists, but the path is usually much longer and more winding than the BFS result.

### Path Tracing

As each algorithm explores, every node stores a pointer to the node it came from (its **parent**). When the end node is reached, the path is traced backwards through these parents to the start, then reversed so it runs from start to end. If no path exists, a message is printed to the console.

### Path Animation

`AnimatePath()` reveals the found path one node every few frames, then loops back to the start. Before each new search, `ResetNodes()` clears the visited state, parents, and step counts so the next path can be drawn cleanly.

## 📚 What I Learned

This project provided an opportunity to practice several programming and algorithm concepts:

- Implementing Breadth-First Search and Depth-First Search.
- Comparing how different search strategies explore a grid.
- Using `std::queue` and `std::stack` as the core of search algorithms.
- Representing a grid as a 2D `std::vector`.
- Using parent pointers to reconstruct a path.
- Generating random obstacles and positions.
- Animating results over time with frame counters.
- Separating grid logic and node rendering into different files.

## 🔮 Future Improvements

Some ideas for future development include:

- Add an A* search to compare against BFS and DFS.
- Animate the search exploring the grid, not just the final path.
- Let the user place walls, start, and end nodes with the mouse.
- Show path length and number of nodes visited for each algorithm.
- Connect the pathfinding to a playable Snake that moves along the path toward the fruit.
- Add an on-screen message when no path is found.

## 👨‍💻 Author

Created as a student programming project.

---

**Thanks for checking out my AI Snake project!** 🐍
