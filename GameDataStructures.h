// GameDataStructures.h
#pragma once
#include <iostream>
#include <string>

using namespace std;

// Action Ticker singly linked list
class TickerNode {
public:
    string message;
    TickerNode* next;
    TickerNode(const string& msg) : message(msg), next(nullptr) {}
};

class ActionTickerQueue {
private:
    TickerNode *front, *rear;
    int count;
    const int MAX_LOGS = 5;

public:
    ActionTickerQueue() : front(nullptr), rear(nullptr), count(0) {}
    ~ActionTickerQueue() {
        while (front != nullptr) dequeue();
    }

    // adding to queue
    void enqueue(const string& msg) {
        TickerNode* newNode = new TickerNode(msg);
        if (rear == nullptr) front = rear = newNode;
        else { rear->next = newNode; rear = newNode; }
        count++;
        if (count > MAX_LOGS) dequeue();
    }

    // deleting from queue
    void dequeue() {
        if (front == nullptr) return;
        TickerNode* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
    }
 
    void displayTicker() const {
        cout << "\n Recent Actions" << endl;
        TickerNode* temp = front;
        while (temp != nullptr) {
            cout << " > " << temp->message << endl;
            temp = temp->next;
        }
        cout << "-------" << endl;
    }
};

//  Across Clues  - Doubly Linked List
class AcrossNode {
public:
    int number;
    string text;
    AcrossNode *next, *prev;
    AcrossNode(int num, const string& txt) : number(num), text(txt), next(nullptr), prev(nullptr) {}
};

class DLLAcrossClues {
private:
    AcrossNode *head, *tail, *current;
public:
    DLLAcrossClues() : head(nullptr), tail(nullptr), current(nullptr) {}
    ~DLLAcrossClues() {
        AcrossNode* temp = head;
        while (temp != nullptr) {
            AcrossNode* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    // insert action in DLL
    void insert(int num, const string& txt) {
        AcrossNode* newNode = new AcrossNode(num, txt);
        if (!head) head = tail = current = newNode;
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }
    void nextClue() { if (current && current->next) current = current->next; }
    void prevClue() { if (current && current->prev) current = current->prev; }
    // Clue display
    void display() const { 
        cout << "\033[36m" << "\n--- Across Clues ---" << "\033[0m" << endl;
        AcrossNode* temp = head;
        while (temp != nullptr) {
            if (temp == current) {
                cout << "\033[32m" << " -> [" << temp->number << "] " << temp->text << "\033[0m" << endl;
            } else {
                cout << "    [" << temp->number << "] " << temp->text << endl;
            }
            temp = temp->next;
        }
    }
};

//  Down Clues using circular linked list
class DownNode {
public:
    int number;
    string text;
    DownNode* next;
    DownNode(int num, const string& txt) : number(num), text(txt), next(nullptr) {}
};

class CLLDownClues {
private:
    DownNode *tail, *current;
public:
    CLLDownClues() : tail(nullptr), current(nullptr) {}
    ~CLLDownClues() {
        if (!tail) return;
    
        
        DownNode* curr = tail->next;
        tail->next = nullptr; 
    
        // delete list
        while (curr != nullptr) {
            DownNode* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    // insert in list
    void insert(int num, const string& txt) {
        DownNode* newNode = new DownNode(num, txt);
        if (!tail) {
            tail = current = newNode;
            tail->next = tail;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
    }
    void cycleNext() { if (current) current = current->next; }
    // display down clues
    void display() const { 
        cout << "\033[36m" << "--- Down Clues ---" << "\033[0m" << endl;
        if (!tail) return;
        DownNode* temp = tail->next; 
        do {
            if (temp == current) {
                cout << "\033[32m" << " -> [" << temp->number << "] " << temp->text << "\033[0m" << endl;
            } else {
                cout << "    [" << temp->number << "] " << temp->text << endl;
            }
            temp = temp->next;
        } while (temp != tail->next);
    }
};

// Undo/Redo using Stack 
class MoveRecord {
public:
    int row, col;
    string direction, word;
    MoveRecord() : row(0), col(0), direction(""), word("") {}
    MoveRecord(int r, int c, const string& dir, const string& w) : row(r), col(c), direction(dir), word(w) {}
};

class UndoStack {
private:
    static const int MAX_MOVES = 50;
    MoveRecord moves[MAX_MOVES];
    int topIndex;

public:
    UndoStack() { topIndex = -1; }
    // Time: O(1), Space: O(1)
    void push(int r, int c, const string& dir, const string& w) {
        if (topIndex < MAX_MOVES - 1) moves[++topIndex] = MoveRecord(r, c, dir, w);
    }
    // Time: O(1), Space: O(1)
    MoveRecord pop() {
        if (topIndex >= 0) return moves[topIndex--];
        return MoveRecord(-1, -1, "", "");
    }
    bool isEmpty() const { return topIndex == -1; }
};