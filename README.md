# Otari-Roster

For my semester project, I am working on a simple game using C++20. The game is based on Pathfinder. There are two heroes and three monsters in the game. They take turns attacking each other until one side wins.

The main purpose of this project is to use the things I learned in class throughout this semester.


## Characters

| Name | Type | Health |
|---|---|---:|
| Valeros | Hero | 24 |
| Merisiel | Hero | 15 |
| Giant Rat | Monster | 8 |
| Giant Spider | Monster | 16 |
| Skeleton Guard | Monster | 4 |

## What My Program Doess

- Shows all the characters.
- Decides who goes first.
- Runs combat rounds.
- Searches for a character by name.
- Calculates damage and remaining health.
- Skips defeated characters.
- Shows which side wins.
- Frees memory when the program closes.

## Classes

I used three main classes in this project.

- **Combatant:** The main class that stores the common information about each character.
- **Hero:** A derived class for heroes.
- **Monster:** A derived class for monsters.

Hero and Monster inherit from Combatant. They have different ways of taking their turns. This demonstrates inheritance and polymorphism.

## Sorting and Searching

I chose insertion sort because there are not many characters in my program. It puts the characters in order based on their initiative. If two characters have the same initiative, their original order stays the same.

I used linear search to find characters by their name. It checks each character until it finds the correct one.

Insertion sort needs at most 45 comparisons for 10 characters. Linear search needs at most 10 comparisons.

## How Combat Works

Each character takes a turn. The program rolls a number between 1 and 20 and adds the attack bonus. If the result is equal to or higher than the target's armor class, the attack hits.

The character loses health when attacked successfully. When their health reaches zero, they cannot attack anymore.

I used a fixed random seed of 1437 so the results can be repeated in the same environment.

## How to Run My Program

Open the terminal inside the project folder and run these commands:

```
cmake -S . -B build
cmake --build build
./build/otari_roster
```

## Menu Options

1. Show all characters.
2. Run a combat round.
3. Search for a character.
4. Exit the program.

## Project Files

- `app/` contains the main program.
- `include/` contains the header files.
- `src/` contains the C++ code.
- `docs/` contains the project documents.
- `CMakeLists.txt` helps build the program.

  <img width="206" height="356" alt="Screenshot 2026-12-03 at 10 58 56 AM" src="https://github.com/user-attachments/assets/a0c44edc-45a9-49d4-80a5-d0d92d134d36" />


## SDLC

There are five stages in this project.

1. **Planning:** Decide what will be included in the project.
2. **Analysis:** Decide what classes, functions and data are needed.
3. **Design:** Make diagrams to show how the program works.
4. **Development:** Write the C++ code.
5. **Maintenance:** Test the program and fix bugs.

## Testing

My testing plan is to check if the characters are sorted correctly, searching works, attacks work and the program ends properly. I will also check for memory problems and use GDB to find and fix bugs.

## Limitations

I wanted to keep this project simple and within the given requirements. Therefore, I did not include:

- Range and positioning
- Spells
- Skills
- Items
- Critical hits
- Conditions

## Conclusion

The purpose of this project is to understand how different C++ concepts work together. I wanted to make a simple program that is easy to understand and covers the requirements of my semester project.
