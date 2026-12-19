// === ConstraintGraph.h ===
#pragma once
#include <string>
#include <vector>
#include <unordered_set> 
#include "CrosswordGrid.h"
#include "DictionaryBST.h"

using namespace std;

class IntersectionEdge {
private:
    int targetNodeId, myCharIndex, targetCharIndex;
public:
    IntersectionEdge(int target, int myIdx, int targetIdx) : targetNodeId(target), myCharIndex(myIdx), targetCharIndex(targetIdx) {}
    int getTargetNodeId() const { return targetNodeId; }
    int getMyCharIndex() const { return myCharIndex; }
    int getTargetCharIndex() const { return targetCharIndex; }
};

class WordSlotNode {
private:
    int id, row, col, length;
    string direction, currentWord;
    vector<IntersectionEdge> edges;
public:
    WordSlotNode(int i, int r, int c, const string& dir, int len);
    int getId() const { return id; }
    int getRow() const { return row; }
    int getCol() const { return col; }
    const string& getDirection() const { return direction; }
    int getLength() const { return length; }
    const string& getCurrentWord() const { return currentWord; }
    void setCurrentWord(const string& word) { currentWord = word; }
    void setChar(int index, char c) { currentWord[index] = c; }
    char getChar(int index) const { return currentWord[index]; }
    void addIntersection(int targetId, int myIdx, int targetIdx);
    const vector<IntersectionEdge>& getEdges() const { return edges; }
};

class ConstraintGraph {
private:
    DictionaryBST* dictRef;
    vector<WordSlotNode> nodes;
    vector<int> topologicalOrder;
    
    unordered_set<string> usedWords; 

    void addNode(int id, int r, int c, const string& dir, int len);
    void addEdge(int idA, int idB, int indexA, int indexB);

public:
    ConstraintGraph();
    void setDictionary(DictionaryBST* d);
    void buildFromGrid(const CrosswordGrid& grid);
    void generateTopologicalOrder();
    bool solveRecursive(int step);
    void applyToGrid(CrosswordGrid& grid);
    
    bool getSlotCoordinates(const string& dir, int clueIndex, int& r, int& c, int& len) const;
    int getNodeId(const string& dir, int clueIndex) const;
    void runBFS(int startNodeId) const;
    int countClues(const string& dir) const;
    string getWordByClue(const string& dir, int clueIndex) const;
};