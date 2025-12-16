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

    bool IsEmpty() const
    {
        return (head == nullptr);
    }

    void insert(T value)
    {
        Node<T>* newNode = new Node<T>(value);

        if (head == nullptr)
        {
            head = newNode;
        }
        else {
            Node<T>* temp = head;
            while (temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        size++;
    }

    bool search(T value)
    {
        Node<T>* temp = head;
        while (temp != nullptr)
        {
            if (temp->data == value) return true;
            temp = temp->next;
        }
        return false;
    }

    bool remove(T value)
    {
        if (IsEmpty()) return false;

        if (head->data == value)
        {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }

        Node<T>* current = head;
        while (current->next != nullptr)
        {
            if (current->next->data == value)
            {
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

    T Peek() const
    {
        if (IsEmpty()) return T();
        return head->data;
    }

    void print() const
    {
        Node<T>* current = head;
        while (current)
        {
            cout << current->data << " -> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }

    ~LinkedList()
    {
        Node<T>* current = head;
        while (current != nullptr)
        {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
    }
};