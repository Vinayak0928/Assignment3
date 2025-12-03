 Dino Runner Game - README

This document provides a detailed analysis of the C-based console Dino Runner Game. The game simulates a side-scrolling environment where the player controls a dinosaur that must jump over obstacles to score points.


1. Overview of the Game

The program is a simple console-based infinite runner game inspired by the Chrome Dino game. It uses ASCII graphics, smooth jumping mechanics, obstacle movement, scoring, and collision detection.

The game keeps running until the player collides with an obstacle.

2. Key Features

 Dino character displayed using ASCII art

 Smooth jump mechanics using float-based height control

 Two moving obstacles

 Increasing difficulty (speed increases as score rises)

Animated ground effect

 Beep sounds for jump and game over

Clear screen redraw for animation


3. Code Structure Breakdown**

3.1 Headers Used**

stdio.h – Input/output
conio.h – Keyboard input (_kbhit() & _getch())
windows.h – Cursor control, Sleep, Beep
stdlib.h, time.h – Random generation for obstacles


4. Important Functions

4.1 gotoxy(x, y)

Moves the console cursor to draw characters at specific coordinates.

4.2 drawDino(x, y)

Prints the dinosaur using multi-line ASCII:
  00  
 (..)
 /||\

Coordinates update dynamically based on jump height.

5. Game Mechanics Analysis

5.1 Jump System

jumpY stores upward movement
jumping == 1 → increasing height
When peak (10 units) is reached → falling begins
Smooth jump effect due to float increment (1.2) and decrement (1.0)

5.2 Obstacles

Two obstacles:

obs1 starting at 60
obs2 starting at 90
Both move left each frame.
When they go off-screen, they respawn with random spacing.

5.3 Difficulty Increase

Every time a player passes an obstacle:

* Score increases
* Game speed improves

5.4 Collision Detection

Collision occurs when:

* Obstacle X equals Dino X (or ±2)
* Dino is on the ground (dinoFootY >= 14)

If collision happens → game ends.

6. Visual Components

6.1 Dino

Displayed at dynamic Y-position depending on jump height.

6.2 Obstacles

Represented as:
####

6.3 Ground Animation

Creates an illusion of movement:

_ _   _ _   _ _

Pattern shifts by incrementing groundShift.

7. Sound Effects

* Jump → High beep (800 Hz)
* Game Over → Low beep (300 Hz)

Adds auditory feedback, improving gameplay experience.

8. Score Rendering

Score printed at the top-left (0,0) using gotoxy().


Conclusion

The Dino Runner game effectively uses console graphics, animation, and sound to create an engaging C-based game. The logic is clean, efficient, and easy to modify for advanced features.


