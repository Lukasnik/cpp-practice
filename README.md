# C++ Practice

Repository with my practice projects while learning C++.

These games and programs aren't meant to be finished or polished — I build them purely to learn and practice C++.

**How to Build & Run some of my projects (Windows):**

```bash
git clone https://github.com/Lukasnik/cpp-practice.git
```

```bash
cd cpp-practice/<name-of-the-project-folder>
```

```bash
g++ <main-file-name>.cpp -o <new-file-name>
```

```bash
./<new-file-name>.exe
```

For example:
1. `git clone https://github.com/Lukasnik/cpp-practice.git`

2. `cd cpp-practice/02_TicTacToe`

3. `g++ main.cpp -o main`

4. `./main.exe`
   
Note: Some projects require extra libraries, such as Raylib, to run.

## Projects

### *01_GuessTheNumber*

Easy console game where you have to guess a number and the game tells you higher/lower.

<p align="center">
    <img src="01_GuessTheNumber\images\preview1.jpg" width="45%" alt="GuessTheNumber"/>
</p>

**Learned:**
- [x] If, else if, else
- [x] Generating random numbers
- [x] Basics of terminal output and input
- [x] Basic game loop
- [x] Functions

---

### *02_TicTacToe*

Everyone knows what this game is about.

<p align="center">
    <img src="02_TicTacToe\images\in-game-image1.jpg" width="45%" alt="TicTacToe1"/>
    <img src="02_TicTacToe\images\in-game-image2.jpg" width="45%" alt="TicTacToe2"/>
</p>

**Learned:**
- [x] 2D arrays and arrays generally
- [x] Some TUI design
- [x] More of while and for

---

### *03_Snake*

Everyone knows the game.

<p align="center">
  <img src="03_Snake\media\preview.gif" width="400" alt="Snake preview">
</p>

**Learned:**
- [x] Basic Raylib structure
- [x] Working with pixels and FPS
- [x] Working with program that doesn't wait for inputs

---

### *04_Pong*

Everyone knows Pong.

<p align="center">
  <img src="04_Pong\media\pong-preview.gif" width="400" alt="Pong preview">
</p>

**Learned:**
- [x] STRUCTS
- [x] Code finally looks much much cleaner
- [x] Well organized and pretty code
- [x] Functions don't require hundreds of args to work

---

### *05_Breakout*

This game is actually fully playable. You can even win.

<p align="center">
  <img src="05_Breakout\media\breakout-preview.gif" width="400" alt="Breakout preview">
</p>

**Learned:**
- [x] Vectors inside structs
- [x] enum class for different states (MENU, PLAYING, GAME OVER...)
- [x] Multiple files for code