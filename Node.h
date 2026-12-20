#pragma once
#include <cstddef>
template<class T>
class Node
{
private:
    T Data;
    Node* Next;
public:
    Node(T d) { Data = d; Next = NULL; }

    void Set_Data(T d) { Data = d; }
    void Set_Next(Node* N) { Next = N; }
    T Get_Data() { return Data; }
    Node* Get_Next() { return Next; }
};
