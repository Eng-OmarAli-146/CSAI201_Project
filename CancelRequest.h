#pragma once
#include <iostream>
using namespace std;
class CancelRequest
{
private:
    int RID;
    int CT;
public:
    CancelRequest(int rid = 0, int ct = 0);
    int getRID();
    int getCT();
};

ostream& operator<<(ostream& out, CancelRequest& r);
