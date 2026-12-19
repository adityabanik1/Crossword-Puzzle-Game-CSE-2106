# Crossword Puzzle Game (CSE 2106)

A terminal-based crossword puzzle game written in C++.

## How to Build and Run
```bash
g++ main.cpp GameEngine.cpp CrosswordGrid.cpp DictionaryBST.cpp ConstraintGraph.cpp Leaderboard.cpp -o main.exe
./main.exe
```

## Notes
- Uses `words.txt` for the dictionary and clues.
- High scores are saved in `leaderboard.txt`.
