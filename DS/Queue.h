#pragma once
#include "Node.h"
#include <iostream>
using namespace std;

template <typename T>

class Queue{
private:
    Node<T>* front;
    Node<T>* rear;
    int size;

public:
    Queue(){
        front= nullptr;
        rear= nullptr;
        size=0;
    }

    bool IsEmpty() const{
        return (front==nullptr);
    }

    bool enqueue(T NewEntry){
        Node<T>* NewNode= new Node<T>(NewEntry);

        if (IsEmpty()){
            front= NewNode;
        }
        else{
            rear->next= NewNode;
        }
        rear= NewNode;
        size++;
        return true;
    }

    bool dequeue()
    {
        if (IsEmpty()) {
            return false;
        }

        Node<T>* temp= front;
        front =front->next;

        if (front== nullptr){
            rear= nullptr;
        }
        delete temp;
        size--;
        return true;
    }

    bool dequeue(T& result)
    {
        if (IsEmpty()) {
            return false;
        }
        result= front->data;
        return dequeue();
    }

    T peek() const{
        if (IsEmpty()) {
            return nullptr;
        }
        return front->data;
    }

    bool peek(T& result) {
        if (IsEmpty()) {
            return false;
        }
        result= front->data;
        return true;
    }

    int getSize() const {
        return size; }

    void print() const{
        Node<T>* current= front;
        while (current){
            cout<<current->data<<" ";
            current=current->next;
        }
        cout<<endl;
    }

    ~Queue(){
        while (dequeue());
    }
};