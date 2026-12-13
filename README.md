# League Management System

A menu-driven C++ console program for managing a small football league. You enter
the teams once, then record match results. The program keeps the league table, names
the top scoring team and shows simple statistics for the whole league.

CF117 (Introduction to Programming) course project.

## What it does

When it starts, the program asks for the number of teams (2 to 8) and then a name for
each team. After that it shows a menu:

```
--- MENU ---
1) record a match
2) show the table
3) top scorer
4) statistics
5) exit
```

- **record a match** asks for the home team number, the away team number and the goals
  for each side. The match is saved straight away and the numbers are updated:
  played, wins, draws, losses, goals for, goals against and points.
- **show the table** prints the league table sorted by points, then by goal difference,
  then by goals scored, and prints who is leading.
- **top scorer** prints the team that scored the most goals (it counts the team, not an
  individual player).
- **statistics** prints how many matches were played, how many goals were scored and the
  average number of goals per match, rounded to two decimals.

Points follow the usual rule: 3 points for a win, 1 point for a draw, 0 for a loss.

## Concepts the program uses

- arrays of `int` and `string` for the team data (`tname`, `p`, `w`, `d`, `l`, `gf`, `ga`, `pts`)
- a `const int` for the win points and for the maximum number of teams
- a separate function, `readNum()`, that reads a number and asks again if the user types
  something else (it uses `cin >>`, `cin.clear()` and `cin.ignore()`)
- `do while` loops for the team count and for the menu, `while` inside `readNum()`
- a `for` loop to read the team names and to print the table
- a `switch` statement for the menu choices, with a `default` case for a wrong choice
- `if` / `else if` / `else` to decide win, draw or loss
- a bubble sort over an index array (`order`) to rank the teams without moving the data
- input checks: team count between 2 and 8, team numbers that exist, a team cannot play
  itself, and goals cannot be negative
- `iomanip`: `setw`, `left`, `fixed` and `setprecision` to line up the table and the average
- `iostream` and `string` only, no other libraries

## Files

- `LeagueManagement.cpp` - the whole program, one source file, no other dependencies.

## How to run

### Visual Studio

1. Create a new **Empty Project** (C++), for example `League Management System`.
2. Add `LeagueManagement.cpp` to **Source Files**.
3. Build with **Ctrl+Shift+B**, then run with **Ctrl+F5**.

### g++

```
g++ LeagueManagement.cpp -o league
./league
```

On Windows the executable gets an `.exe` extension:

```
g++ LeagueManagement.cpp -o league.exe
league.exe
```

## Sample session

Four teams, two matches recorded, then the table, the top scorer and the statistics.
The program prints the menu again after every action; the repeated menus are left out
here.

```
===== LEAGUE MANAGER =====
Enter the teams, then record the match results.
The program builds the table and shows the top scorer.

How many teams? (2 to 8): 4

Team 1 name: Ahly
Team 2 name: Masry
Team 3 name: Ismaily
Team 4 name: Zamalek

--- MENU ---
1) record a match
2) show the table
3) top scorer
4) statistics
5) exit
your choice: 1

teams:
  1) Ahly
  2) Masry
  3) Ismaily
  4) Zamalek
home team number: 1
away team number: 2
goals for Ahly: 2
goals for Masry: 1

  saved: Ahly 2 - 1 Masry

your choice: 1

teams:
  1) Ahly
  2) Masry
  3) Ismaily
  4) Zamalek
home team number: 3
away team number: 4
goals for Ismaily: 1
goals for Zamalek: 1

  saved: Ismaily 1 - 1 Zamalek

your choice: 2

---------------------------------------------
#   team          P   W   D   L   GF   GA   GD   Pts
---------------------------------------------
1   Ahly          1   1   0   0   2    1    1    3
2   Ismaily       1   0   1   0   1    1    0    1
3   Zamalek       1   0   1   0   1    1    0    1
4   Masry         1   0   0   1   1    2    -1   0
---------------------------------------------
leader: Ahly with 3 points

your choice: 3

  top scorer: Ahly with 2 goals

your choice: 4

  matches played : 2
  goals scored   : 5
  goals per match: 2.50

your choice: 5

bye
```

## Notes

- Team names have to be one word each, because the program reads them with `cin >>`.
- If you type letters where a number is expected, the program says `that's not a number`
  and asks again instead of looping forever.
- "Top scorer" means the team with the most goals scored, not a single player.
