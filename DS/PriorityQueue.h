#pragma once
#include <iostream>
using namespace std;
template <typename T>

class PriorityQueue
{
private:
    struct PQNode
    {
        T data;
        int priority;
        PQNode* next;

        PQNode(T value, int p) 
        {
            data= value;
            priority= p;
            next= nullptr;
        }
    };

    PQNode* head;
    int size;

public:
    PriorityQueue(){
        head= nullptr;
        size= 0;
    }

    bool IsEmpty() const{
        return (head==nullptr);
    }

    bool enqueue(T data,int p) {
        PQNode* NewNode= new PQNode(data, p);

        if (IsEmpty() || p > head->priority){
            NewNode->next= head;
            head= NewNode;
        }
        else{
            PQNode* current= head;
            while (current->next != nullptr && current->next->priority>= p) 
            {
                current= current->next;
            }

            NewNode->next= current->next;
            current->next= NewNode;
        }

       size++;
        return true;
    }

    bool dequeue(T& result){
        if (IsEmpty()) {
            return false;
        }

        PQNode* temp= head;
        result= head->data;
        head= head->next;

        delete temp;
        size--;
        return true;
    }

    bool dequeue(){
        if (IsEmpty()) {
            return false;
        }
        PQNode* temp= head;
        head= head->next;
        delete temp;
        size--;
        return true;
    }

    T peek() const
    {
        if (IsEmpty()) {
            return nullptr;
        }
        return head->data;
    }
    int getSize() const { 
        return size;
    }

    void print() const
    {
        PQNode* current =head;
        while (current){
            cout <<current->data <<"(Pri:" << current->priority<<")";
            current= current->next;
        }
        cout<<endl;
    }

    ~PriorityQueue() 
    {
        while (dequeue());
    }
};