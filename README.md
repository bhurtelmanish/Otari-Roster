# Otari-Roster

## About my project

For my semester project, I made a simple combat game using C++20. The game is based on Pathfinder. There are two heroes and three monsters. They take turns attacking each other until one side wins.

The main purpose of my project is to use the things I learned in class throughout this semester.

## Characters

**Heroes**
- Valeros
- Merisiel

**Monsters**
- Giant Rat
- Giant Spider
- Skeleton Guard

## Features

- Display all characters.
- Sort characters by initiative.
- Run combat rounds.
- Search for a character by name.
- Calculate damage and remaining health.
- Display the winning team.

## Project Structure

| File or folder | Purpose |
|---|---|
| app | Main program and menu |
| include | Header files |
| src | Class and function implementations |
| docs | Project documentation |
| flowcharts | Flowcharts and class diagram |
| CMakeLists.txt | Builds the project |
| CHANGELOG.md | Changes made during development |
| Otari_Planning.docx | Project planning |
| Otari_Analysis.docx | Project analysis |

## Concepts I Used

- Classes and objects
- Inheritance
- Polymorphism
- Abstract classes
- Pointers and arrays
- Dynamic memory
- Insertion sort
- Linear search

## How to Build and Run

First, configure the project:

`cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug`

Build the project:

`cmake --build build`

Run the program:

`./build/otari_roster`

## How to Play

1. Print the roster.
2. Run one combat round.
3. Find a character by name.
4. Quit the game.

Keep selecting option 2 until one team wins.

## Project Development

I followed the software development life cycle for this project.

- Planning
- Analysis
- Design
- Development
- Maintenance

During development, I had a compilation error because the main function was written twice. I fixed it by removing the duplicate function.

## Author

Manish Bhurtel

COSC 1437 — Individual Semester Project
