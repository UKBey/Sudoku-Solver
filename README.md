# Sudoku AI Solver

A constraint-propagation based Sudoku solver written in C++. The solver applies a series of logical solving techniques iteratively until the puzzle is either fully solved or no further progress can be made.

## How It Works

The solver uses a 9×9 possibility grid (`options[9][9][9]`) to track which values are still candidates for each cell. On each iteration, it applies multiple solving strategies.

## Project Structure

```
sudokuai/
├── sudokuai.cpp        # Entry point — runs the solve loop
├── sudokuClass.h       # Sudoku class declaration
├── sudokuClass.cpp     # Solving logic implementation
├── Tactics.txt         # Algorithm checklist
└── maps.txt            # Sample puzzle boards for testing
```

## Building

Requires a C++11 compatible compiler (e.g. `g++`).

```bash
g++ sudokuai.cpp sudokuClass.cpp -o sudokuai
```

Or use the included VS Code task (`Ctrl+Shift+B`).

## Usage

```bash
./sudokuai
```

On startup, choose an input mode:

- **1 — Manual Input:** Enter each row of the puzzle as a 9-digit string (use `0` for empty cells).
- **2 — Preset Puzzle:** Uses the hardcoded puzzle in `sudokuClass.cpp` (Master difficulty by default).

### Example — Manual Input

```
Give input(1) or Use Values(2): 1
Enter row (use 0 for empty): 060040800
Enter row (use 0 for empty): 800720309
...
```

### Example Output

```
Give input(1) or Use Values(2): 2
  -----------------------
 | 0 6 0 | 0 4 0 | 8 0 0 |
 | 8 0 0 | 7 2 0 | 3 0 9 |
 | 4 0 0 | 0 0 0 | 0 0 6 |
  -----------------------
 | 7 0 0 | 1 0 0 | 0 9 0 |
 | 0 0 8 | 0 7 0 | 0 0 2 |
 | 0 9 0 | 5 0 0 | 0 0 4 |
  -----------------------
 | 0 0 6 | 0 0 0 | 0 0 0 |
 | 0 0 4 | 0 0 7 | 0 1 5 |
 | 1 0 9 | 2 0 4 | 6 8 0 |
  -----------------------
Sudoku has been solved in 3 steps
  -----------------------
 | 9 6 2 | 3 4 5 | 8 7 1 |
 | 8 1 5 | 7 2 6 | 3 4 9 |
 | 4 3 7 | 8 9 1 | 2 5 6 |
  -----------------------
 | 7 4 3 | 1 6 2 | 5 9 8 |
 | 6 5 8 | 4 7 9 | 1 3 2 |
 | 2 9 1 | 5 3 8 | 7 6 4 |
  -----------------------
 | 5 8 6 | 9 1 3 | 4 2 7 |
 | 3 2 4 | 6 8 7 | 9 1 5 |
 | 1 7 9 | 2 5 4 | 6 8 3 |
  -----------------------
```

## Sample Puzzles

Several puzzles of varying difficulty are available in [`maps.txt`](maps.txt):

- Boş (Empty)
- Kolay (Easy)
- Zor (Hard)
- Uzman (Expert)
- Usta (Master)
- Ekstrem (Extreme)
