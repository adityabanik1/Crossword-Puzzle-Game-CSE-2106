// === Queue.h ===
#pragma once
#include <stdexcept>

template <typename T>
class QNode {
public:
    T data;
    QNode* next;
    QNode(const T& d) : data(d), next(nullptr) {}
};

template <typename T>
class Queue {
private:
    QNode<T>* frontNode;
    QNode<T>* rearNode;
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
    
    ~Queue() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    // Time: O(1), Space: O(1)
    void enqueue(const T& item) {
        QNode<T>* newNode = new QNode<T>(item);
        if (rearNode == nullptr) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    // Time: O(1), Space: O(1)
    void dequeue() {
        if (isEmpty()) return;
        QNode<T>* temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr;
        }
        delete temp;
        count--;
    }

    // Time: O(1)
    T front() const {
        if (isEmpty()) throw std::out_of_range("Queue is empty");
        return frontNode->data;
    }

    // Time: O(1)
    bool isEmpty() const {
        return frontNode == nullptr;
    }

    // Time: O(1)
    int size() const {
        return count;
    }
};