#include "PriorityQueueUR.h"
#include <iostream>
using namespace std;
PriorityQueueUR::PriorityQueueUR()
{
    head = NULL;
    count = 0;

PriorityQueueUR::~PriorityQueueUR()
{
    Ticket* dummy;
    while (removeHighest(dummy)) {}
}
void PriorityQueueUR::insert(Ticket* t)
{
    Node<Ticket*>* newNode = new Node<Ticket*>(t);
    if (head == NULL || comparePriority(t, head->Get_Data()))
    {
        newNode->Set_Next(head);
        head = newNode;
    }
    else
    {
        Node<Ticket*>* prev = head;
        Node<Ticket*>* cur = head->Get_Next();
        while (cur != NULL && !comparePriority(t, cur->Get_Data()))
        {
            prev = cur;
            cur = cur->Get_Next();
        }
        newNode->Set_Next(cur);
        prev->Set_Next(newNode);
    }
    count++;
}
bool PriorityQueueUR::removeHighest(Ticket*& t)
{
    if (isEmpty())
        return false;
    Node<Ticket*>* cur = head;
    t = cur->Get_Data();
    head = head->Get_Next();

    cur->Set_Next(NULL);
    delete cur;
    cur = NULL;
    count--;
    return true;
}
bool PriorityQueueUR::peek(Ticket*& t)
{
    if (isEmpty())
        return false;
    t = head->Get_Data();
    return true;
}
bool PriorityQueueUR::isEmpty() { return head == NULL; }
int PriorityQueueUR::size() { return count; }
void PriorityQueueUR::display()
{
    Node<Ticket*>* temp = head;
    while (temp != NULL)
    {
        cout << *(temp->Get_Data()) << " ";
        temp = temp->Get_Next();
    }
    cout << endl;
}
bool PriorityQueueUR::comparePriority(Ticket* a, Ticket* b)
{
    if (a->getPR() != b->getPR())
        return a->getPR() > b->getPR();    
    if (a->getQT() != b->getQT())
        return a->getQT() < b->getQT();    
    return a->getRID() < b->getRID();       
}
