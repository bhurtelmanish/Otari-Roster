# Otari Encounter Roster — Analysis

COSC 1437 | Project B | SDLC Analysis

## 1. Classes and data

I plan to use three classes: Combatant, Hero and Monster. Combatant is abstract and stores the shared statistics. Hero and Monster inherit those statistics and override take_turn and describe. Neither derived class needs extra data members. The roster is a fixed-size array of ten Combatant pointers, with five occupied entries. Each object is created with new and deleted once through its base pointer before exit.

| Protected member | Type | Source or purpose |
|---|---|---|
| name | std::string | Name on character sheet or monster stat block |
| side | std::string | Hero or Monster, based on roster category |
| max_hp | int | Maximum HP from source |
| current_hp | int | Initially max_hp; changes during rounds |
| armor_class | int | AC from source |
| attack_bonus | int | Primary Strike modifier |
| damage | int | Flat damage calculated from primary Strike |
| initiative_modifier | int | Perception modifier from source |
| initiative | int | Initially 0; set to d20 + initiative_modifier |

### Roster statistics
| Name / side | HP | AC | Attack | Perception | Source |
|---|---|---|---|---|---|
| Valeros / Hero | 24 | 18 | +9 | +5 | Fighter PDF p. 2 |
| Merisiel / Hero | 15 | 18 | +7 | +7 | Rogue PDF p. 2 |
| Giant Rat / Monster | 8 | 15 | +7 | +5 | GM Guide p. 4 |
| Giant Spider / Monster | 16 | 17 | +9 | +7 | GM Guide p. 8 |
| Skeleton Guard / Monster | 4 | 16 | +6 | +2 | GM Guide p. 9 |

Guide references use printed page numbers (PDF pages 6, 10 and 11 respectively). Hero references use PDF page numbers. Values are hard-coded in main; no data files are read.

## 2. Damage conversion and behavior

The assignment uses integer arithmetic: damage = (N * (M + 1)) / 2 + B, where N is the number of dice, M is the number of sides, and B is the bonus. Integer division discards the fractional part before adding the bonus.

| Combatant / Strike | Source damage | Calculation | Flat damage |
|---|---|---|---|
| Valeros / longsword | 1d8+4 | (1*9)/2+4 | 8 |
| Merisiel / rapier | 1d6+4 | (1*7)/2+4 | 7 |
| Giant Rat / jaws | 1d6+1 | (1*7)/2+1 | 4 |
| Giant Spider / fangs | 1d6+2 | (1*7)/2+2 | 5 |
| Skeleton Guard / claw | 1d4+2 | (1*5)/2+2 | 4 |

The source for each Strike is the same page listed in the roster table. Only the basic Strike is used; venom, resistances, special abilities, range, positioning, spells, skills, items, critical hits and conditions are not implemented.

### Behavior rules
Hero::take_turn selects the living monster with the lowest current HP. If two targets have equal HP, the first in roster order is selected. Monster::take_turn selects the first living hero in roster order. If no target exists, the function returns without attacking. Both describe overrides print name, side, current HP and AC.

An attack uses std::rand() % 20 + 1, adds attack_bonus, and hits when the total is at least the target AC. A hit subtracts flat damage, with HP clamped to zero. A miss changes nothing. Each attack prints the attacker, target, roll, bonus, total, target AC and result; a hit also prints damage and remaining target HP. No critical-hit rules are applied.

Initiative is rolled once for each combatant at startup. std::srand(1437) is called once in main. The roster is sorted once before the menu begins. A round visits each living combatant in order, skipping defeated entries. When one side has no living members, the winner is announced and further rounds are refused.

## 3. Function interfaces — classes

All functions below are planned public members. The nine data members are protected. The constructors initialize the shared fields, and the derived constructors supply their own side. A Combatant* is used for polymorphic behavior calls; side is only used to identify eligible targets or the winner.

| Signature | Purpose |
|---|---|
| Combatant(const std::string& name, const std::string& side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier) | Initializes shared fields, current HP and initiative. |
| virtual ~Combatant() | Allows safe deletion through a base pointer. |
| virtual void take_turn(Combatant* roster[], int count) = 0 | Pure virtual: selects and attacks a target using derived behavior. |
| virtual void describe() const = 0 | Pure virtual: prints combatant information. |
| bool is_alive() const | Returns true if current HP is positive. |
| void take_damage(int amount) | Subtracts nonnegative damage and clamps HP to zero. |
| void roll_initiative() | Stores a d20 roll plus the Perception modifier. |
| void attack(Combatant& target) | Resolves and prints one attack against the target. |
| const std::string& get_name() const | Returns the stored name. |
| const std::string& get_side() const | Returns the stored side. |
| int get_initiative() const | Returns the initiative total. |
| int get_current_hp() const | Returns remaining HP. |

### Derived class interfaces
Both Hero and Monster use the following constructor parameter list: const std::string& name, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier. Their constructors have no return type. Their destructors are implicit and virtual through Combatant.

| Signature | Purpose |
|---|---|
| Hero(parameters above) | Initializes Combatant with side Hero. |
| Monster(parameters above) | Initializes Combatant with side Monster. |
| void Hero::take_turn(Combatant* roster[], int count) override | Attacks the lowest-HP living monster. |
| void Monster::take_turn(Combatant* roster[], int count) override | Attacks the first living hero. |
| void Hero::describe() const override | Prints the hero's information. |
| void Monster::describe() const override | Prints the monster's information. |

## 4. Function interfaces — roster and main

The free functions work with the occupied portion of the fixed-size pointer array. count is the number of valid entries (0 to 10). No function owns or deletes the pointers except main. Sorting changes pointer order, not the objects themselves.

| Signature | Purpose |
|---|---|
| void sort_by_initiative(Combatant* roster[], int count) | Stable insertion sort in descending initiative order. |
| int find_by_name(Combatant* roster[], int count, const std::string& name) | Returns the first exact matching index or -1. |
| void run_round(Combatant* roster[], int count) | Calls take_turn through each living combatant's base pointer. |
| bool combat_over(Combatant* roster[], int count) | Returns true if either side has no living combatants. |
| void print_roster(Combatant* roster[], int count) | Calls describe through every base pointer, including defeated entries. |
| int main() | Creates and sorts the roster, handles menu choices, announces the winner and deletes all objects. |

### Menu and input contract
The menu has four choices: print roster, run one round, find by name and quit. I will read full lines with std::getline and compare menu input to the strings 1, 2, 3 and 4. Invalid input prints a message and returns to the menu. End-of-file exits cleanly. Search accepts an exact case-sensitive name, including spaces. A successful search calls describe; an unsuccessful search prints a not-found message.

The round counter starts at zero and increases only when a round actually runs. Before running a round, main checks combat_over. After the round, main checks again and scans for living heroes to identify the winning side. If neither side is alive, it reports no winner. The program does not reset HP or reroll initiative between rounds.

### Implementation constraints
The only planned headers are <iostream>, <iomanip>, <string> and <cstdlib>. No standard-library containers or sorting/searching algorithms are used. The three classes have separate header and source files; roster functions go in roster.h and roster.cpp, and main goes in app/main.cpp. CMake uses C++20. The names of functions and variables use underscores, and class names begin with capital letters.

## 5. Sorting and searching

### Stable insertion sort
I chose insertion sort because the roster has at most ten entries and the algorithm is easy to implement with a fixed-size array. Starting at index 1, save the current pointer as the key. Shift earlier pointers right while their initiative is strictly less than the key's initiative, then insert the key in the gap. Equal initiatives are never shifted past each other, so the original order of tied combatants is preserved. The result is descending initiative order.

| Step | Initiative order (letters identify entries) |
|---|---|
| Start | A:12, B:18, C:12, D:20 |
| Insert B | B:18, A:12, C:12, D:20 |
| Insert C | B:18, A:12, C:12, D:20 |
| Insert D | D:20, B:18, A:12, C:12 |

A stays before C, demonstrating stability. Worst-case initiative comparisons occur when the initial order is strictly ascending: 1 + 2 + ... + (n-1) = n(n-1)/2. For five combatants this is 10 comparisons; for ten it is 45. Best case is n-1 comparisons for n >= 1. Worst-case time is O(n²), and extra space is O(1). These counts refer to initiative comparisons, not loop-bound checks.

### Linear search
I chose linear search because the roster is sorted by initiative, not by name. Binary search requires the data to be ordered by the search key, so it cannot reliably find a name in this roster. Sorting again by name would disrupt the required initiative order. Linear search checks each name from index zero, returns the first exact match, and returns -1 after the last entry if no match exists.

Using the sorted example above, searching for A checks D, B and A, then returns index 2. Searching for an absent name checks all four entries and returns -1. Worst-case name comparisons are n (five for this roster, ten at maximum capacity); best case is one for a nonempty roster. Worst-case time is O(n) in roster entries and extra space is O(1). An empty roster returns -1 without comparisons.

### References
Course: Replacement Project: Otari Encounter Roster, COSC 1437, Analysis and Program Requirements. Pathfinder Beginner Box: Pregen Fighter and Rogue PDFs, p. 2 each; Game Masters Guide, printed pp. 4, 8, 9. This is a proposed interface contract; subsequent design and code must match it.
