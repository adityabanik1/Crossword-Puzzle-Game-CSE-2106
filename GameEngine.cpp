// GameEngine.cpp
#include "GameEngine.h"
#include "Config.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <chrono>

using namespace std;

GameEngine::GameEngine() : currentScore(0) {
    puzzleGraph.setDictionary(&dictionary);
    currentLevel = 1;
    isTimeAttack = false;
    timeLimitSeconds = 0;
}

void GameEngine::startGame() {
    cout << YELLOW << "  C++ DSA CROSSWORD ENGINE" << RESET << endl;
    
    // Load dictionary first to pick wordds
    loadWordsFromFile("words.txt"); 

    // Pre game Menu
    cout << "\nSelect Difficulty Level:\n";
    cout << "1. Novice (3-4 letter words)\n";
    cout << "2. Advanced (5+ letter words)\n";
    cout << "3. Master (Mixed + 3-Minute Time Attack)\n";
    cout << "Choice: ";

    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush clear and optimization
        choice = 1;
    }

    currentLevel = (choice >= 1 && choice <= 3) ? choice : 1;
    isTimeAttack = (currentLevel == 3);

    if (isTimeAttack) {
        timeLimitSeconds = 180; // 3 minute timer
        cout << RED << "Time Attack Mode Enabled: 3 Minutes to solve" << RESET << "\n";
    }

    cout << YELLOW << "Generating Level " << currentLevel << " template..." << RESET << "\n";
    
    //  Generates procedures based on selected level
    generatePuzzleFromTemplate(currentLevel);

    if (isTimeAttack) {
        startTime = chrono::steady_clock::now(); // start timer
    }

    // Main Game Loop
    while (true) {
        playTurn();
    }
}

// BST usage
void GameEngine::loadWordsFromFile(const string& filename) {
    ifstream file(filename);
    string line;
    
    if (file.is_open()) {
        while (getline(file, line)) {
            if (line.empty()) continue; 

            int delimiterPos = line.find('|');
            if (delimiterPos != string::npos) {
                string word = line.substr(0, delimiterPos);
                string clue = line.substr(delimiterPos + 1);

                // fix string length problems
                if (!word.empty() && word.back() == '\r') word.pop_back();
                if (!clue.empty() && clue.back() == '\r') clue.pop_back();

                dictionary.insert(word, clue);  
                flatDictionary.push_back(word); 
            }
        }
        file.close();
        quickSortDictionary(); 
        //cout << " Successfully loaded dictionary and clues from " << filename << endl;
    } else {
        cout << RED << "Could not open " << filename << ". Loading default dictionary." << RESET << endl;
        const string defaults[][2] = {
            {"CAT", "A small domesticated carnivorous mammal."}, 
            {"APPLE", "A round fruit with red or green skin."}, 
            {"CAR", "A four-wheeled road vehicle."}, 
            {"MAP", "A diagram representation of an area."}
        };
        for(auto& pair : defaults) {
            dictionary.insert(pair[0], pair[1]);
            flatDictionary.push_back(pair[0]);
        }
        quickSortDictionary();
    }
}

// Quick sort use
int GameEngine::partitionDictionary(int low, int high) {
    string pivot = flatDictionary[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (flatDictionary[j] <= pivot) {
            i++;
            swap(flatDictionary[i], flatDictionary[j]);
        }
    }
    swap(flatDictionary[i + 1], flatDictionary[high]);
    return i + 1;
}

void GameEngine::quickSortHelper(int low, int high) {
    if (low < high) {
        int pi = partitionDictionary(low, high);
        quickSortHelper(low, pi - 1);
        quickSortHelper(pi + 1, high);
    }
}

void GameEngine::quickSortDictionary() {
    if (!flatDictionary.empty()) {
        quickSortHelper(0, static_cast<int>(flatDictionary.size()) - 1);
    }
    cout << " Sorted Dictionary Loaded \n" << endl;
}

// binary search use
bool GameEngine::binarySearchWord(const string& target) const {
    if (flatDictionary.empty()) return false; 
    
    int left = 0, right = flatDictionary.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (flatDictionary[mid] == target) return true;
        if (flatDictionary[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return false;
}

void GameEngine::generatePuzzleFromTemplate(int level) {
    // Reset grids to #
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            solutionGrid.setCell(r, c, '#');
            grid.setCell(r, c, '#');
        }
    }

    switch(level) {
        case 1: // Novice: 3 to 4 letter words
            solutionGrid.clearCell(1,1); solutionGrid.clearCell(1,2); solutionGrid.clearCell(1,3); solutionGrid.clearCell(1,4);
            solutionGrid.clearCell(2,3); solutionGrid.clearCell(3,3); solutionGrid.clearCell(4,3);
            solutionGrid.clearCell(3,1); solutionGrid.clearCell(3,2); solutionGrid.clearCell(3,4);
            break;

        case 2: // Advanced: 5+ letter words
            solutionGrid.clearCell(2,1); solutionGrid.clearCell(2,2); solutionGrid.clearCell(2,3); 
            solutionGrid.clearCell(2,4); solutionGrid.clearCell(2,5); solutionGrid.clearCell(2,6);
            solutionGrid.clearCell(0,4); solutionGrid.clearCell(1,4); solutionGrid.clearCell(3,4); solutionGrid.clearCell(4,4);
            solutionGrid.clearCell(4,2); solutionGrid.clearCell(4,3); solutionGrid.clearCell(4,5); solutionGrid.clearCell(4,6);
            break;

        case 3: // Master: Mixed + timer
            solutionGrid.clearCell(1,1); solutionGrid.clearCell(1,2); solutionGrid.clearCell(1,3); solutionGrid.clearCell(1,4); solutionGrid.clearCell(1,5);
            solutionGrid.clearCell(2,1); solutionGrid.clearCell(3,1); solutionGrid.clearCell(4,1); solutionGrid.clearCell(5,1);
            solutionGrid.clearCell(2,5); solutionGrid.clearCell(3,5); solutionGrid.clearCell(4,5); solutionGrid.clearCell(5,5);
            solutionGrid.clearCell(5,2); solutionGrid.clearCell(5,3); solutionGrid.clearCell(5,4);
            break;
            
        default:
            std::cout << RED << " Invalid level." << RESET << "\n";
            return;
    }

    // put . in grid
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            if (solutionGrid.getCell(r, c) == '.') {
                grid.clearCell(r, c);
            }
        }
    }

    // Execute Graph & DFS logic to generate ghost board
    puzzleGraph.buildFromGrid(solutionGrid);
    
    if (puzzleGraph.solveRecursive(0)) {
        puzzleGraph.applyToGrid(solutionGrid);
        cout << GREEN << " Ghost Board generated successfully." << RESET << endl;
        
        // Linked lists
        int acrossCount = puzzleGraph.countClues("Across");
        for (int i = 1; i <= acrossCount; i++) {
            string word = puzzleGraph.getWordByClue("Across", i);
            string clue = dictionary.getClue(word);
            acrossClues.insert(i, clue);
        }

        int downCount = puzzleGraph.countClues("Down");
        for (int i = 1; i <= downCount; i++) {
            string word = puzzleGraph.getWordByClue("Down", i);
            string clue = dictionary.getClue(word);
            downClues.insert(i, clue);
        }

    } else {
        cout << RED << " Failed to generate board with current dictionary constraints." << RESET << endl;
    }
}

bool GameEngine::checkTimeStatus() {
    if (!isTimeAttack) return true; 

    auto currentTime = chrono::steady_clock::now();
    chrono::duration<double> elapsedSeconds = currentTime - startTime;

    if (elapsedSeconds.count() >= timeLimitSeconds) {
        cout << RED << " TIME'S UP! GAME OVER." << RESET << endl;
        return false; 
    }

    int remaining = timeLimitSeconds - static_cast<int>(elapsedSeconds.count());
    cout << YELLOW << " [Time Remaining: " << remaining / 60 << "m " << remaining % 60 << "s]" << RESET << endl;
    return true; 
}

void GameEngine::playTurn() {
    if (!checkTimeStatus()) {
        cout << "\nPress Enter to view final score...";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        endGame();
        exit(0); 
    }

    // ui design locking
    cout << "\033[2J\033[1;1H";

    cout << CYAN << "=== Terminal Crossword ===" << RESET << endl;
    grid.displayGrid();
    acrossClues.display();
    downClues.display();
    ticker.displayTicker();

    cout << YELLOW << "\nCurrent Score: " << currentScore << " pts" << RESET << endl;
    if (isTimeAttack) checkTimeStatus(); 

    cout << "\n--- Player Options ---" << endl;
    cout << "1. Solve a Clue" << endl;
    cout << "2. Next Across Clue" << endl;
    cout << "3. Cycle Down Clue" << endl;
    cout << "4. Undo Last Move" << endl;
    cout << "5. Redo Last Undone Move" << endl;
    cout << "6. Auto-Solve Current Puzzle (Cheat!)" << endl;
    cout << "7. Verify Word Exists (Binary Search)" << endl;
    cout << "8. Trace Intersections (BFS Graph Diagnostic)" << endl;
    cout << "9. Submit Puzzle & Exit Game" << endl;
    cout << "Choose an option: ";

    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "\n Invalid input, enter a number" << RESET << endl;
        cout << "\nPress enter to continue.."; cin.get();
        return;
    }

    if (choice == 2) {
        acrossClues.nextClue();
        ticker.enqueue("Selected next Across clue"); 
        return;
    } else if (choice == 3) {
        downClues.cycleNext();
        ticker.enqueue("Selected next Down clue");  
        return;
    } else if (choice == 4) {
        if (undoStack.isEmpty()) {
            cout << RED << "\n Nothing to undo" << RESET << endl;
        } else {
            MoveRecord lastMove = undoStack.pop();
            redoStack.push(lastMove.row, lastMove.col, lastMove.direction, lastMove.word);

            if (lastMove.direction == "Across") {
                for (int i = 0; i < lastMove.word.length(); i++) grid.setCell(lastMove.row, lastMove.col + i, '.');
            } else if (lastMove.direction == "Down") {
                for (int i = 0; i < lastMove.word.length(); i++) grid.setCell(lastMove.row + i, lastMove.col, '.');
            }
            ticker.enqueue("Undid move: " + lastMove.word);
            currentScore -= 10;
            cout << GREEN << "\n Move undone" << RESET << endl;
        }
        cout << "\nPress enter to continue"; cin.ignore(); cin.get();
        return;
    } else if (choice == 5) {
        if (redoStack.isEmpty()) {
            cout << RED << "\n nothing to redo" << RESET << endl;
        } else {
            MoveRecord restoredMove = redoStack.pop();
            undoStack.push(restoredMove.row, restoredMove.col, restoredMove.direction, restoredMove.word);

            if (restoredMove.direction == "Across") {
                for (int i = 0; i < restoredMove.word.length(); i++) grid.setCell(restoredMove.row, restoredMove.col + i, restoredMove.word[i]);
            } else if (restoredMove.direction == "Down") {
                for (int i = 0; i < restoredMove.word.length(); i++) grid.setCell(restoredMove.row + i, restoredMove.col, restoredMove.word[i]);
            }
            ticker.enqueue("Redid move: " + restoredMove.word);
            currentScore += 10;
            cout << GREEN << "\n Move redone." << RESET << endl;
        }
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    } else if (choice == 6) {
        for(int r = 0; r < GRID_SIZE; r++) {
            for(int c = 0; c < GRID_SIZE; c++) {
                grid.setCell(r, c, solutionGrid.getCell(r, c));
            }
        }
        ticker.enqueue("Used Auto solve cheat");
        currentScore -= 100; 
        cout << GREEN << "\n Puzzle solved automatically!" << RESET << endl;
        cout << "\nPress enter to continue.."; cin.ignore(); cin.get();
        return;
    } else if (choice == 7) {
        string target;
        cout << CYAN << "\n Binary search dictionary Lookup" << RESET << endl;
        cout << "Enter word to verify (UPPERCASE): ";
        cin >> target;
        if (binarySearchWord(target)) {
            cout << GREEN << " YES! '" << target << "' was found" << RESET << endl;
        } else {
            cout << RED << "NO '" << target << "' didnt exist in the dictionary" << RESET << endl;
        }
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    } else if (choice == 8) {
        int clueNum; string dir;
        cout << CYAN << "\n BFS Graph Diagnostic Tool" << RESET << endl;
        cout << "Enter Clue Number and Direction to map (e.g., 1 Across): ";
        if (!(cin >> clueNum >> dir)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }
        int startId = puzzleGraph.getNodeId(dir, clueNum);
        if (startId != -1) {
            puzzleGraph.runBFS(startId);
        } else {
            cout << RED << "Clue not found" << RESET << endl;
        }
        cout << "\nPresse nter to continue"; cin.ignore(); cin.get();
        return;
    } else if (choice == 9) {
        endGame();
        exit(0); 
    }
    
    else if (choice != 1) {
        cout << RED << "\n invalid choice" << RESET << endl;
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    }

    int clueNum;
    string direction, userWord;

    cout << "Enter Clue Number (ex - 1): ";
    if (!(cin >> clueNum)) {
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << RED << "\n Invalid input" << RESET << endl;
        cout << "\nPress enter to continue..."; cin.get();
        return;
    }

    cout << "Enter direction (Across/Down): ";
    cin >> direction;
    if (direction != "Across" && direction != "Down") {
        cout << RED << "\n Invalid direction - either 'Across' or 'Down'" << RESET << endl;
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    }

    int row, col, length;
    if (!puzzleGraph.getSlotCoordinates(direction, clueNum, row, col, length)) {
        cout << RED << "\n Error: Clue " << clueNum << "-" << direction << " doesnt exist in board" << RESET << endl;
        cout << "\nPress Enter to continue..."; cin.ignore(); cin.get();
        return;
    }

    cout << "Enter your answer word (" << length << " letters, UPPERCASE): ";
    cin >> userWord;

    if ((int)userWord.length() != length) {
        cout << RED << "\n Error: word must be exactly " << length << " letters long" << RESET << endl;
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    }

    bool isCorrect = true;
    
    if (direction == "Across") {
        for (int i = 0; i < userWord.length(); i++) {
            if (userWord[i] != solutionGrid.getCell(row, col + i)) isCorrect = false;
        }
    } else if (direction == "Down") {
        for (int i = 0; i < userWord.length(); i++) {
            if (userWord[i] != solutionGrid.getCell(row + i, col)) isCorrect = false;
        }
    }

    if (!isCorrect) {
        cout << RED << "\n incorrect Guess! Word doesnt match puzzle's solution" << RESET << endl;
        currentScore -= 5; 
        cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
        return;
    }

    if (direction == "Across") {
        for (int i = 0; i < userWord.length(); i++) grid.setCell(row, col + i, userWord[i]);
    } else if (direction == "Down") {
        for (int i = 0; i < userWord.length(); i++) grid.setCell(row + i, col, userWord[i]);
    }

    undoStack.push(row, col, direction, userWord);
    while (!redoStack.isEmpty()) redoStack.pop();

    ticker.enqueue("Solved " + to_string(clueNum) + "-" + direction + ": " + userWord);
    currentScore += 50;
    
    // WIN CONDITION TRACKER
    bool puzzleComplete = true;
    for (int r = 0; r < GRID_SIZE; r++) {
        for (int c = 0; c < GRID_SIZE; c++) {
            if (solutionGrid.getCell(r, c) != '#' && grid.getCell(r, c) != solutionGrid.getCell(r, c)) {
                puzzleComplete = false;
                break;
            }
        }
        if (!puzzleComplete) break;
    }

    if (puzzleComplete) {
        cout << "\033[2J\033[1;1H"; 
        cout << GREEN << " PUZLE SOLVED !! " << RESET << endl;
        
        currentScore += 200; 
        
        if (isTimeAttack) {
            auto finishTime = chrono::steady_clock::now();
            chrono::duration<double> elapsedSeconds = finishTime - startTime;
            int timeBonus = (timeLimitSeconds - static_cast<int>(elapsedSeconds.count())) * 3;
            if (timeBonus > 0) {
                currentScore += timeBonus;
                cout << YELLOW << "Time Bonus: +" << timeBonus << " pts!" << RESET << endl;
            }
        }
        
        cout << "\nPress Enter to view final score..."; 
        cin.ignore(); cin.get();
        endGame();
        exit(0); 
    }

    cout << GREEN << "\n Word placed successfully!" << RESET << endl;
    cout << "\nPress enter to continue..."; cin.ignore(); cin.get();
}

void GameEngine::endGame() {
    cout << "\033[2J\033[1;1H"; 
    cout << CYAN << " Game Over " << RESET << endl;
    cout << "Final Score: " << currentScore << " pts\n" << endl;
    
    string playerName;
    cout << "Enter your name for the Leaderboard: ";
    cin >> playerName;

    leaderboard.addScore(playerName, currentScore);
    leaderboard.displayLeaderboard();
    
    cout << "\nPress enter to exit...";
    cin.ignore(); cin.get();
}