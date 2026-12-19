// ConstraintGraph.cpp
#include "ConstraintGraph.h"
#include "Queue.h"
#include <iostream>
#include <algorithm> 
#include <random>    

// create string of length len only of . s
WordSlotNode::WordSlotNode(int i, int r, int c, const string& dir, int len) 
    : id(i), row(r), col(c), direction(dir), length(len) {
    currentWord = string(len, '.');
}

// track down intersection
void WordSlotNode::addIntersection(int targetId, int myIdx, int targetIdx) {
    edges.push_back(IntersectionEdge(targetId, myIdx, targetIdx));
}

// constructor for the constraint graph
ConstraintGraph::ConstraintGraph() : dictRef(nullptr) {}

void ConstraintGraph::setDictionary(DictionaryBST* d) { dictRef = d; }

// addnode function
void ConstraintGraph::addNode(int id, int r, int c, const string& dir, int len) {
    nodes.push_back(WordSlotNode(id, r, c, dir, len));
}

// add edge function
void ConstraintGraph::addEdge(int idA, int idB, int indexA, int indexB) {
    nodes[idA].addIntersection(idB, indexA, indexB);
    nodes[idB].addIntersection(idA, indexB, indexA);
}

// find  interestctions
void ConstraintGraph::buildFromGrid(const CrosswordGrid& grid) {
    nodes.clear();
    usedWords.clear(); 
    int nextId = 0;
    
    // across words
    for (int r = 0; r < GRID_SIZE; r++) {
        int c = 0;
        while (c < GRID_SIZE) {
            if (grid.getCell(r, c) == '.') {
                int startCol = c, length = 0;
                while (c < GRID_SIZE && grid.getCell(r, c) == '.') { length++; c++; }
                if (length > 1) addNode(nextId++, r, startCol, "Across", length);
            } else c++;
        }
    }

    // down words
    for (int c = 0; c < GRID_SIZE; c++) {
        int r = 0;
        while (r < GRID_SIZE) {
            if (grid.getCell(r, c) == '.') {
                int startRow = r, length = 0;
                while (r < GRID_SIZE && grid.getCell(r, c) == '.') { length++; r++; }
                if (length > 1) addNode(nextId++, startRow, c, "Down", length);
            } else r++;
        }
    }

    // intersection check and addd
    for (size_t i = 0; i < nodes.size(); i++) {
        for (size_t j = i + 1; j < nodes.size(); j++) {
            if (nodes[i].getDirection() != nodes[j].getDirection()) {
                const WordSlotNode& across = (nodes[i].getDirection() == "Across") ? nodes[i] : nodes[j];
                const WordSlotNode& down = (nodes[i].getDirection() == "Down") ? nodes[i] : nodes[j];

                // intersection collision check
                if (down.getCol() >= across.getCol() && down.getCol() < across.getCol() + across.getLength() &&
                    across.getRow() >= down.getRow() && across.getRow() < down.getRow() + down.getLength()) {
                    int acrossLetterIdx = down.getCol() - across.getCol();
                    int downLetterIdx = across.getRow() - down.getRow();
                    addEdge(across.getId(), down.getId(), acrossLetterIdx, downLetterIdx);
                }
            }
        }
    }
    // topological sort to sort intersection letters based on number
    generateTopologicalOrder();
}

// topological sorrt construction
void ConstraintGraph::generateTopologicalOrder() {
    topologicalOrder.clear();
    for (size_t i = 0; i < nodes.size(); i++) topologicalOrder.push_back(i);

    for (size_t i = 0; i < topologicalOrder.size(); i++) {
        for (size_t j = 0; j < topologicalOrder.size() - i - 1; j++) {
            int id1 = topologicalOrder[j];
            int id2 = topologicalOrder[j + 1];
            if (nodes[id1].getEdges().size() < nodes[id2].getEdges().size()) {
                swap(topologicalOrder[j], topologicalOrder[j + 1]);
            }
        }
    }
    cout << "\033[90m" << "[System] Topological solve order generated successfully." << "\033[0m" << endl;
}

// recursive dfs with backtracking
bool ConstraintGraph::solveRecursive(int step) { // step - count word nos
    if (step >= (int)topologicalOrder.size()) return true;

    int nodeId = topologicalOrder[step];
    WordSlotNode& currentNode = nodes[nodeId];

    string originalPattern = currentNode.getCurrentWord();
    vector<string> candidates = dictRef->getWordsMatchingPattern(originalPattern);

    std::random_device rd;
    std::default_random_engine rng(rd());
    std::shuffle(candidates.begin(), candidates.end(), rng);

    for (const string& candidate : candidates) {
        if (usedWords.count(candidate) > 0) continue; 

        currentNode.setCurrentWord(candidate);
        usedWords.insert(candidate); 
        
        bool isValid = true;
        vector<char> previousChars;
        const vector<IntersectionEdge>& edges = currentNode.getEdges();

        for (const IntersectionEdge& edge : edges) {
            int targetId = edge.getTargetNodeId();
            int myIdx = edge.getMyCharIndex();
            int targetIdx = edge.getTargetCharIndex();

            char myChar = candidate[myIdx];
            char targetChar = nodes[targetId].getChar(targetIdx);
            previousChars.push_back(targetChar);

            if (targetChar != '.' && targetChar != myChar) {
                isValid = false;
                break;
            }
            nodes[targetId].setChar(targetIdx, myChar);
        }

        if (isValid) {
            if (solveRecursive(step + 1)) return true; 
        }

        for (size_t i = 0; i < previousChars.size(); i++) {
            int targetId = edges[i].getTargetNodeId();
            int targetIdx = edges[i].getTargetCharIndex();
            nodes[targetId].setChar(targetIdx, previousChars[i]);
        }
        
        usedWords.erase(candidate); 
    }
    
    currentNode.setCurrentWord(originalPattern);
    return false; 
}

void ConstraintGraph::applyToGrid(CrosswordGrid& grid) {
    for (const WordSlotNode& node : nodes) {
        string word = node.getCurrentWord();
        int r = node.getRow();
        int c = node.getCol();
        if (node.getDirection() == "Across") {
            for (int i = 0; i < node.getLength(); ++i) grid.setCell(r, c + i, word[i]);
        } else {
            for (int i = 0; i < node.getLength(); ++i) grid.setCell(r + i, c, word[i]);
        }
    }
}

bool ConstraintGraph::getSlotCoordinates(const string& dir, int clueIndex, int& r, int& c, int& len) const {
    int count = 1;
    for (const WordSlotNode& node : nodes) {
        if (node.getDirection() == dir) {
            if (count == clueIndex) {
                r = node.getRow();
                c = node.getCol();
                len = node.getLength();
                return true;
            }
            count++;
        }
    }
    return false;
}

int ConstraintGraph::getNodeId(const string& dir, int clueIndex) const {
    int count = 1;
    for (const WordSlotNode& node : nodes) {
        if (node.getDirection() == dir) {
            if (count == clueIndex) return node.getId();
            count++;
        }
    }
    return -1;
}

// pure bfs algo
void ConstraintGraph::runBFS(int startNodeId) const {
    if (startNodeId < 0 || startNodeId >= (int)nodes.size()) return;

    vector<bool> visited(nodes.size(), false);
    
    Queue<int> q; 

    q.enqueue(startNodeId);
    visited[startNodeId] = true;

    cout << "\033[36m" << "\n=== BFS Intersection Analysis ===" << "\033[0m" << endl;
    cout << "Tracing connections layer by layer:" << endl;

    int layer = 0;
    while (!q.isEmpty()) { 
        int levelSize = q.size();
        cout << "\033[33m" << "Layer " << layer++ << ": " << "\033[0m";
        
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.dequeue(); 
            
            cout << "[" << nodes[curr].getDirection() << " at (" << nodes[curr].getRow() << "," << nodes[curr].getCol() << ")] ";

            for (const IntersectionEdge& edge : nodes[curr].getEdges()) {
                int neighbor = edge.getTargetNodeId();
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.enqueue(neighbor); 
                }
            }
        }
        cout << endl;
    }
    cout << "\033[36m" << "==============" << "\033[0m" << endl;
}

int ConstraintGraph::countClues(const string& dir) const {
    int count = 0;
    for (const WordSlotNode& node : nodes) {
        if (node.getDirection() == dir) count++;
    }
    return count;
}

string ConstraintGraph::getWordByClue(const string& dir, int clueIndex) const {
    int count = 1;
    for (const WordSlotNode& node : nodes) {
        if (node.getDirection() == dir) {
            if (count == clueIndex) return node.getCurrentWord();
            count++;
        }
    }
    return "";
}