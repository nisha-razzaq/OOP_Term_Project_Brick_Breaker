# Brick Breaker

<div align="center">

**A colorful console arcade game built with C++ and Object-Oriented Programming**

[![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?style=for-the-badge&logo=windows&logoColor=white)](https://www.microsoft.com/windows)
[![Project](https://img.shields.io/badge/Project-OOP-lightgrey?style=for-the-badge)](#)

<br>

```text
╔════════════════════════════════════════════════════════════════╗
║  ██████╗ ██████╗ ██╗ ██████╗██╗  ██╗     ██╗  ██╗██████╗      ║
║  ██╔══██╗██╔══██╗██║██╔════╝██║ ██╔╝     ██║ ██╔╝██╔══██╗     ║
║  ██████╔╝██████╔╝██║██║     █████╔╝█████╗█████╔╝ ████╔██║     ║
║  ██╔══██╗██╔══██╗██║██║     ██╔═██╗╚════╝██╔═██╗ ██╔═╝██║     ║
║  ██████╔╝██║  ██║██║╚██████╗██║  ██╗     ██║  ██╗██████╔╝     ║
║  ╚═════╝ ╚═╝  ╚═╝╚═╝ ╚═════╝╚═╝  ╚═╝     ╚═╝  ╚═╝╚═════╝      ║
╚════════════════════════════════════════════════════════════════╝
```

*Destroy the wall. Catch the power-ups. Beat your high score.*

</div>

---

## 🎮 Gameplay

Guide the paddle, keep the ball in play, and clear every brick. Each completed level advances the difficulty, while reinforced bricks require two hits and random power-ups can change the course of the game.

<table>
<tr>
<td width="33%" align="center">

### 🧱 Normal Bricks
**10 points**

Destroyed with one hit

</td>
<td width="33%" align="center">

### 🛡️ Reinforced Bricks
**30 points**

Require two hits

</td>
<td width="33%" align="center">

### ⚡ Power-Ups
**50 points**

Expand paddle or add a life

</td>
</tr>
</table>

## ⌨️ Controls

| Key | Action |
|---|---|
| `A` or `←` | Move paddle left |
| `D` or `→` | Move paddle right |
| `ESC` | Quit the game |
| Any key | Start from the title screen |

## 🚀 Getting Started

### Requirements

- Windows 10 or 11
- A C++ compiler with Windows API support
- MinGW / MinGW-w64 with `g++`

### Build

Open **PowerShell** or **Command Prompt** inside the project directory and compile every source file:

```powershell
g++ main.cpp GameEngine.cpp Entities.cpp Bricks.cpp ConsoleUI.cpp -o BrickBreaker.exe
```

### Run

```powershell
.\BrickBreaker.exe
```

The game stores the best score in `brick_highscore.txt` and automatically updates it after a completed run.

## ✨ Features

- Real-time paddle and ball movement
- Normal and reinforced brick types
- Increasing levels and bonus points
- Wide-paddle power-up
- Extra-life power-up
- Persistent high-score saving
- Colored Windows console graphics
- Arcade collision sounds
- Live HUD for score, level, lives, and high score

## 🧠 Object-Oriented Design

The project uses several core OOP concepts:

| Concept | Implementation |
|---|---|
| **Abstraction** | `GameObject` defines shared state and pure virtual operations |
| **Inheritance** | `Paddle`, `Ball`, `PowerUp`, and `Brick` derive from base types |
| **Polymorphism** | Bricks override `takeHit()` and `draw()` for different behavior |
| **Encapsulation** | Ball direction, paddle bounds, brick health, and score state are managed inside classes |
| **Composition** | `GameEngine` coordinates entities, levels, power-ups, collisions, and the game loop |

## 📁 Project Structure

```text
.
├── main.cpp          # Application entry point
├── GameEngine.*      # Game loop, collisions, levels, and score management
├── Entities.*        # Paddle, ball, and power-up classes
├── Bricks.*          # Normal and reinforced brick classes
├── ConsoleUI.*       # Windows console rendering, colors, cursor, and sound
├── GameObject.h      # Shared game-object abstraction
└── brick_highscore.txt
```

## 🏁 Scoring

| Action | Points |
|---|---|
| Normal brick | `10` |
| Reinforced brick | `30` |
| Power-up collected | `50` |
| Level cleared | `250` |

---

<div align="center">

**Built as a C++ semester project using clean console-based OOP architecture.**

</div>
