// === Leaderboard.cpp ===
#include "Leaderboard.h"
#include "Config.h"

Leaderboard::Leaderboard() {
    loadFromFile();
}

// heap sort for fast performance
void Leaderboard::heapifyUp(int index) {
    if (index == 0) return;
    int parent = (index - 1) / 2;
    if (heap[index].score > heap[parent].score) {
        swap(heap[index], heap[parent]);
        heapifyUp(parent);
    }
}

// heapify down
void Leaderboard::heapifyDown(int index, vector<PlayerScore>& targetHeap) {
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;
    int largest = index;

    if (leftChild < targetHeap.size() && targetHeap[leftChild].score > targetHeap[largest].score) {
        largest = leftChild;
    }
    if (rightChild < targetHeap.size() && targetHeap[rightChild].score > targetHeap[largest].score) {
        largest = rightChild;
    }
    if (largest != index) {
        swap(targetHeap[index], targetHeap[largest]);
        heapifyDown(largest, targetHeap);
    }
}

// add score / heapify
void Leaderboard::addScore(const string& name, int score) {
    heap.push_back(PlayerScore(name, score));
    heapifyUp(heap.size() - 1);
    saveToFile(); // Auto-save immediately to prevent data loss
}

void Leaderboard::saveToFile() {
    ofstream file(filename);
    if (file.is_open()) {
        for (const auto& p : heap) {
            file << p.name << " " << p.score << "\n";
        }
        file.close();
    }
}

void Leaderboard::loadFromFile() {
    ifstream file(filename);
    string name;
    int score;
    
    // Check if file exists and has data
    if (file.is_open() && file.peek() != std::ifstream::traits_type::eof()) {
        while (file >> name >> score) {
            heap.push_back(PlayerScore(name, score));
            heapifyUp(heap.size() - 1); // Maintain max-heap property while loading
        }
        file.close();
    } else {
        // Default bots
        addScore("Bot_Master", 300);
        addScore("Bot_Expert", 150);
        addScore("Bot_Novice", 40);
    }
}

// Time: O(N log N) to extract and display, Space: O(N) for temporary heap array
void Leaderboard::displayLeaderboard() {
    cout << YELLOW << "     TOP HIGH SCORES     " << RESET << endl;
    
    if (heap.empty()) {
        cout << " No scores yet! Be the first!" << endl;
        return;
    }

    // Create a copy of the heap so we don't destroy the actual leaderboard while sorting
    vector<PlayerScore> tempHeap = heap;
    vector<PlayerScore> sortedScores;

    // Pop the root (highest score) repeatedly until empty
    while (!tempHeap.empty()) {
        sortedScores.push_back(tempHeap.front());
        tempHeap.front() = tempHeap.back();
        tempHeap.pop_back();
        if (!tempHeap.empty()) {
            heapifyDown(0, tempHeap);
        }
    }

    // Display the top 10 scores
    for (size_t i = 0; i < sortedScores.size() && i < 10; i++) {
        if (i == 0) cout << GREEN; // Highlight 1st place
        cout << " " << i + 1 << ". " << sortedScores[i].name 
             << " - " << sortedScores[i].score << " pts" << endl;
        if (i == 0) cout << RESET;
    }
}