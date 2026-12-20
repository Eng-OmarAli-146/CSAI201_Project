#pragma once
#include <iostream>
#include "Technician.h"
using namespace std;

class AvailableTechnicians {
private:
    struct Node {
        Technician* data;
        Node* next;
        Node(Technician* technician){
            data = technician;
            next = nullptr;
        }
    };
    Node* head;
    int count;
public:
    AvailableTechnicians() {
        head = nullptr;
        count = 0;
    }
    ~AvailableTechnicians() { 
        clear();
    }
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    bool isEmpty(){
        return head == nullptr;
    }
    int size() {
        return count;
    }
    void insert(Technician* technician) {
        if (technician == nullptr) 
            return;
        Node* newNode = new Node(technician);
        if (head == nullptr|| technician->getID() < head->data->getID()) {
            newNode->next = head;
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != nullptr && current->next->data->getID() < technician->getID()) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
        count++;
    }
     
    Technician* removeMin()
    {
        if (isEmpty())
            return nullptr;

        Node* temp = head;

        Technician* technician = temp->data;

        head = head->next;

        delete temp;

        count--;

        return technician;
    }
    
    bool removeByID(int id)
    {
        if (isEmpty())
            return false;

        if (head->data->getID() == id)
        {
            Node* temp = head;

            head = head->next;

            delete temp;

            count--;

            return true;
        }

        Node* current = head;

        while (current->next != nullptr &&
               current->next->data->getID() != id)
        {
            current = current->next;
        }

        if (current->next == nullptr)
            return false;

        Node* temp = current->next;

        current->next = temp->next;

        delete temp;

        count--;

        return true;
    }

    void display(){

        if (isEmpty())
        {
            cout << "empty" << endl;
            return;
        }

        Node* current = head;

        while (current != nullptr)
        {
            cout << current->data->getID();
            if (current->next != nullptr)
                cout << " -> ";

            current = current->next;
        }
        cout << endl;
    }
};