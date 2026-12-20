#pragma once
#include <string>
#include "LinkedQueue.h"
#include "CancelRequest.h"
#include "Ticket.h"
#include "Technician.h"
#include "Location.h"
#include "ProblemCode.h"
#include "PriorityQueueUR.h"
#include "SRQueue.h"
#include "NRQueue.h"
#include "AvailableTechnicians.h"
#include "WorkingTechnicians.h"
#include "CompletedRecords.h"
#include "CancelledRecords.h"
using namespace std;

class Scheduler {
private:
    int numlocations;
    Location* locations;
    int numCodes;
    ProblemCode* codes;
    Technician* allTechs;
    int techCount;
    int stCount;
    int gtCount;
    Ticket* allTickets;
    int ticketCount;
    CancelRequest* allCancels;
    int cancelCount;
    int nrCount;
    int srCount;
    int urCount;
    int catBCount;
    int catHCount;
    string outputFile;
    LinkedQueue<Ticket> allRequests;
    LinkedQueue<CancelRequest> cancelQ;
    PriorityQueueUR urQ;
    SRQueue srQ;
    NRQueue nrQ;
    AvailableTechnicians freeST;
    AvailableTechnicians freeGT;
    WorkingTechnicians busyTechs;
    completedRecords finished;
    cancelledRecords cancelled;

    Ticket* getTicketByID(int rid);
    void completeDue(int t);
    void releaseRequests(int t);
    void proccessCancelRequest(int t);
    void assignTickets(int t);
    void startService(Ticket& ticket, Technician& tech, int t);
    void shouldStop();
    void printStatus(int t);
    void writeOutput(int t);
public:
    Scheduler();
    ~Scheduler();
    bool loadFile(const string& fileName);
    void setOutputFile(const string& fileName);
    void run(bool interactive);
};    