// === Leaderboard.h ===
#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

class PlayerScore {
public:
    string name;
    int score;
    PlayerScore(const string& n, int s) : name(n), score(s) {}
};

class Leaderboard {
private:
    vector<PlayerScore> heap;
    const string filename = "leaderboard.txt"; // Locked constant

    // Standard Max-Heap structural functions
    void heapifyUp(int index);
    void heapifyDown(int index, vector<PlayerScore>& targetHeap);
    
    // File I/O functions
    void saveToFile();
    void loadFromFile();

public:
    Leaderboard();
    void addScore(const string& name, int score);
    void displayLeaderboard();
};