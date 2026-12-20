#pragma once
#include <iostream>
#include "Ticket.h"
using namespace std;

class NRQueue{
private:

    struct Node{

        Ticket* data;
        Node* next;

        Node(Ticket* ticket){
            data = ticket;
            next = nullptr;
        }
    };

    Node* front;
    Node* rear;
    int count;

public:

    NRQueue(){
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    ~NRQueue(){
        clear();
    }

    void clear(){
        while(!isEmpty()){
            dequeue();
        }
    }

    bool isEmpty(){
        return front == nullptr;
    }

    int size(){
        return count;
    }

    void enqueue(Ticket* ticket){
        if (ticket == nullptr) {
            return;
        }
        Node* newNode = new Node(ticket);

        if(isEmpty()){
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
    }

    Ticket* dequeue(){
        if(isEmpty())
            return nullptr;

        Node* temp = front;
        Ticket* ticket = temp->data;
        front = front->next;
        if(front == nullptr)
            rear = nullptr;

        delete temp;
        count--;
        return ticket;
    }

    Ticket* peek(){
        if(isEmpty())
            return nullptr;

        return front->data;
    }


    Ticket* getAt(int idx){
        if(idx < 0 || idx >= count)
            return nullptr;
        Node* current = front;
        while(idx > 0){
            current = current->next;
            idx--;
        }
        return current->data;
    }


    Ticket* removeByID(int RID){
        Node* current = front;
        Node* prev = nullptr;
        while(current != nullptr && current->data->getRID() != RID){
            prev = current;
            current = current->next;
        }
        if(current == nullptr)
            return nullptr;
        if(prev == nullptr)
            front = current->next;
        else
            prev->next = current->next;
        if(current == rear)
            rear = prev;
        Ticket* ticket = current->data;
        delete current;
        count--;
        return ticket;
    }

    void display(){
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        Node* current = front;
        cout << "Queue contents: ";
        while (current != nullptr) {
            cout << *(current->data) << " ";
            current = current->next;
        }
        cout << endl;
    }
};
