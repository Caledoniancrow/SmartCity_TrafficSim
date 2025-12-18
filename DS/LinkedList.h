#pragma once
#include "Node.h"
#include <iostream>
using namespace std;

template <typename T>
class LinkedList
{
private:
    Node<T>* head;
    int size;

public:
    LinkedList()
    {
        head = nullptr;
        size = 0;
    }

    bool IsEmpty() const { return (head == nullptr); }
    int GetSize() const { return size; } // Added Getter

    void insert(T value) {
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node<T>* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newNode;
        }
        size++;
    }

    // NEW: Get item at index (0-based)
    // Returns true if found, puts result in 'item'
    bool get(int index, T& result) const {
        if (index < 0 || index >= size) return false;

        Node<T>* current = head;
        for (int i = 0; i < index; ++i) {
            current = current->next;
        }
        result = current->data;
        return true;
    }

    bool search(T value) {
        Node<T>* temp = head;
        while (temp != nullptr) {
            if (temp->data == value) return true;
            temp = temp->next;
        }
        return false;
    }

    bool remove(T value) {
        if (IsEmpty()) return false;
        if (head->data == value) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        Node<T>* current = head;
        while (current->next != nullptr) {
            if (current->next->data == value) {
                Node<T>* temp = current->next;
                current->next = temp->next;
                delete temp;
                size--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    T Peek() const {
        if (IsEmpty()) return T();
        return head->data;
    }

    void print() const {
        Node<T>* current = head;
        while (current) {
            cout << current->data << " -> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }

    ~LinkedList() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
    }
};