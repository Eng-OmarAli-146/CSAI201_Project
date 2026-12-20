#include "Ticket.h"
using namespace std;
Ticket::Ticket(int rid, int qt, int lid, TicketType t, int pc, int pr)
{
    RID = rid;
    QT = qt;
    LID = lid;
    type = t;
    PC = pc;
    PR = pr;
    AT = 0;
    ST = 0;
    FT = 0;
}
int Ticket::getRID() { return RID; }
int Ticket::getQT() { return QT; }
int Ticket::getLID() { return LID; }
TicketType Ticket::getType() { return type; }
int Ticket::getPC() { return PC; }
int Ticket::getPR() { return PR; }
int Ticket::getAT() { return AT; }
int Ticket::getST() { return ST; }
int Ticket::getFT() { return FT; }
void Ticket::setAT(int at) { AT = at; }
void Ticket::setST(int st) { ST = st; }
void Ticket::setFT(int ft) { FT = ft; }
ostream& operator<<(ostream& out, Ticket& t)
{
    out << "[RID: " << t.getRID() << " | PR: " << t.getPR()
        << " | QT: " << t.getQT() << "]";
    return out;
}
