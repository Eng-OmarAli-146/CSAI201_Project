#pragma once
#include "Node.h"
#include "Ticket.h"
class PriorityQueueUR
{
private:
    Node<Ticket*>* head;
    int count;
public:
    PriorityQueueUR();
    ~PriorityQueueUR();
    void insert(Ticket* t);
    bool removeHighest(Ticket*& t);
    bool peek(Ticket*& t);
    bool isEmpty();
    int size();
    void display();
    bool comparePriority(Ticket* a, Ticket* b);
};
