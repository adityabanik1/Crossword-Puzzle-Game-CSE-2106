// DictionaryBST.cpp
#include "DictionaryBST.h"

// constructor
DictionaryBST::DictionaryBST() : root(nullptr) {}

// destructor
DictionaryBST::~DictionaryBST() {
    destroyRecursive(root);
}

// called by destructor
void DictionaryBST::destroyRecursive(BSTNode* node) {
    if (node) {
        destroyRecursive(node->left);
        destroyRecursive(node->right);
        delete node;
    }
}

// bst used to store words from dictionary
BSTNode* DictionaryBST::insertRecursive(BSTNode* node, const string& newWord, const string& newClue) {
    if (node == nullptr) return new BSTNode(newWord, newClue);
    if (newWord < node->word) node->left = insertRecursive(node->left, newWord, newClue);
    else if (newWord > node->word) node->right = insertRecursive(node->right, newWord, newClue);
    return node;
}

// search for worsd
bool DictionaryBST::searchRecursive(BSTNode* node, const string& target) const {
    if (node == nullptr) return false;
    if (target == node->word) return true;
    if (target < node->word) return searchRecursive(node->left, target);
    return searchRecursive(node->right, target);
}

// search word according to criteria and push it into candidate list
void DictionaryBST::findMatchesRecursive(BSTNode* node, const string& pattern, vector<string>& candidates) const {
    if (node == nullptr) return;

    findMatchesRecursive(node->left, pattern, candidates);

    if (node->word.length() == pattern.length()) {
        bool isMatch = true;
        for (size_t i = 0; i < pattern.length(); i++) {
            if (pattern[i] != '.' && pattern[i] != node->word[i]) {
                isMatch = false;
                break;
            }
        }
        if (isMatch) candidates.push_back(node->word);
    }

    findMatchesRecursive(node->right, pattern, candidates);
}

// insert helper
void DictionaryBST::insert(const string& word, const string& clue) { 
    root = insertRecursive(root, word, clue); 
}

// searching hellper
bool DictionaryBST::isValidWord(const string& word) const { 
    return searchRecursive(root, word); 
}

// search inside bst
vector<string> DictionaryBST::getWordsMatchingPattern(const string& pattern) const {
    vector<string> candidates;
    findMatchesRecursive(root, pattern, candidates);
    return candidates;
}

// Helper to retrieve the actual node
BSTNode* DictionaryBST::findNodeRecursive(BSTNode* node, const string& target) const {
    if (node == nullptr) return nullptr;
    if (target == node->word) return node;
    if (target < node->word) return findNodeRecursive(node->left, target);
    return findNodeRecursive(node->right, target);
}

// function to fetch clue
string DictionaryBST::getClue(const string& word) const {
    BSTNode* result = findNodeRecursive(root, word);
    if (result) return result->clue;
    return "No clue available.";
}