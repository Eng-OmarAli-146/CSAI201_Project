#pragma once
#include <iostream>
using namespace std;

enum class TicketType { NR, SR, UR };

class Ticket
{
private:
    int RID;      
    int QT;       
    int LID;     
    TicketType type;
    int PC;     
    int PR;       
    int AT;       
    int ST;       
    int FT;       
public:
    Ticket(int rid = 0, int qt = 0, int lid = 0,
           TicketType t = TicketType::NR, int pc = 0, int pr = 0);
    int getRID();
    int getQT();
    int getLID();
    TicketType getType();
    int getPC();
    int getPR();
    int getAT();
    int getST();
    int getFT();
    void setAT(int at);
    void setST(int st);
    void setFT(int ft);
};

ostream& operator<<(ostream& out, Ticket& t);
