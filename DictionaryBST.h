// === DictionaryBST.h ===
#pragma once
#include <string>
#include <vector>

using namespace std;

class BSTNode {
private:
    string word;
    string clue; 
    BSTNode* left;
    BSTNode* right;

public:
    BSTNode(const string& w, const string& c) : word(w), clue(c), left(nullptr), right(nullptr) {}
    friend class DictionaryBST;
};

class DictionaryBST {
private:
    BSTNode* root;

    BSTNode* insertRecursive(BSTNode* node, const string& newWord, const string& newClue); // Updated
    bool searchRecursive(BSTNode* node, const string& target) const;
    void findMatchesRecursive(BSTNode* node, const string& pattern, vector<string>& candidates) const;
    void destroyRecursive(BSTNode* node);

    // NEW: Helper to find a specific node
    BSTNode* findNodeRecursive(BSTNode* node, const string& target) const; 

public:
    DictionaryBST();
    ~DictionaryBST(); 
    vector<string> getWordsMatchingPattern(const string& pattern) const;
    
    void insert(const string& word, const string& clue); // Updated
    bool isValidWord(const string& word) const;
    string getClue(const string& word) const;     // NEW: Retrieve clue in O(h) time
};