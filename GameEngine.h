//  GameEngine.h
#pragma once
#include "CrosswordGrid.h"
#include "DictionaryBST.h"
#include "GameDataStructures.h"
#include "Leaderboard.h"
#include "ConstraintGraph.h"
#include <string>
#include <vector>
#include <chrono> // for timer

using namespace std;

class GameEngine {
private:
    CrosswordGrid grid; // visible grid to player
    CrosswordGrid solutionGrid; // hidden ans grid
    DictionaryBST dictionary;
    DLLAcrossClues acrossClues;
    CLLDownClues downClues;
    UndoStack undoStack;
    UndoStack redoStack;
    ActionTickerQueue ticker;
    Leaderboard leaderboard;
    ConstraintGraph puzzleGraph;
    int currentLevel;
    bool isTimeAttack;
    int timeLimitSeconds;
    std::chrono::time_point<std::chrono::steady_clock> startTime;
    int currentScore;

    vector<string> flatDictionary; 

    void generatePuzzleFromTemplate(int level);
    void loadWordsFromFile(const string& filename); 
    void quickSortDictionary();
    void quickSortHelper(int low, int high);
    int partitionDictionary(int low, int high);
    bool binarySearchWord(const string& target) const;
    bool checkTimeStatus();

public:
    GameEngine();
    void playTurn();
    void startGame();
    void endGame();

};