#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <iostream>
#include <stdexcept>
#include <utility>

// T defaults to int so the provided test code can use DoublyLinkedList without <>.
template <typename T = int>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        explicit Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

    Node* nodeAt(int index) const {
        if (index < 0 || index >= count) {
            throw std::out_of_range("List index out of range");
        }
        if (index < count / 2) {
            Node* current = head;
            for (int i = 0; i < index; ++i) current = current->next;
            return current;
        }
        Node* current = tail;
        for (int i = count - 1; i > index; --i) current = current->prev;
        return current;
    }

    void swap(DoublyLinkedList& other) noexcept {
        using std::swap;
        swap(head, other.head);
        swap(tail, other.tail);
        swap(count, other.count);
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    // Deep copy: each list owns its own nodes.
    DoublyLinkedList(const DoublyLinkedList& other) : DoublyLinkedList() {
        try {
            for (Node* current = other.head; current != nullptr; current = current->next) {
                push(current->data);
            }
        } catch (...) {
            clear();
            throw;
        }
    }

    // Copy-and-swap keeps the existing list intact if copying fails.
    DoublyLinkedList& operator=(const DoublyLinkedList& other) {
        if (this != &other) {
            DoublyLinkedList copy(other);
            swap(copy);
        }
        return *this;
    }

    ~DoublyLinkedList() { clear(); }

    void clear() noexcept {
        while (head != nullptr) {
            Node* oldHead = head;
            head = head->next;
            delete oldHead;
        }
        tail = nullptr;
        count = 0;
    }

    void push(const T& data) {
        Node* node = new Node(data);
        node->prev = tail;
        if (tail != nullptr) tail->next = node;
        else head = node;
        tail = node;
        ++count;
    }

    void pop() {
        if (tail == nullptr) return;
        Node* oldTail = tail;
        tail = tail->prev;
        if (tail != nullptr) tail->next = nullptr;
        else head = nullptr;
        delete oldTail;
        --count;
    }

    int size() const { return count; }

    void print() const {
        Node* current = head;
        std::cout << "[";
        while (current != nullptr) {
            std::cout << current->data;
            if (current->next != nullptr) std::cout << ", ";
            current = current->next;
        }
        std::cout << "]\n";
    }

    T& at(int idx) { return nodeAt(idx)->data; }
    const T& at(int idx) const { return nodeAt(idx)->data; }

    void insert(const T& data, int pos) {
        if (pos < 0 || pos > count) throw std::out_of_range("Insert position out of range");
        if (pos == count) {
            push(data);
            return;
        }
        Node* nextNode = nodeAt(pos);
        Node* node = new Node(data);
        node->next = nextNode;
        node->prev = nextNode->prev;
        if (nextNode->prev != nullptr) nextNode->prev->next = node;
        else head = node;
        nextNode->prev = node;
        ++count;
    }

    void remove(int pos) {
        Node* node = nodeAt(pos); // Also validates pos.
        if (node->prev != nullptr) node->prev->next = node->next;
        else head = node->next;
        if (node->next != nullptr) node->next->prev = node->prev;
        else tail = node->prev;
        delete node;
        --count;
    }
};

#endif
