#include "Scheduler.h"
#include <fstream>
#include <iomanip>
using namespace std;

Scheduler::Scheduler()
{
    numLocations = 0;  locations = NULL;
    numCodes = 0;      codes = NULL;
    allTechs = NULL;   techCount = 0;
    stCount = 0;       gtCount = 0;
    allTickets = NULL; ticketCount = 0;
    allCancels = NULL; cancelCount = 0;
    nrCount = 0;       srCount = 0;
    urCount = 0;       catBCount = 0;
    catHCount = 0;
    outputFile = "result.txt";
}

Scheduler::~Scheduler()
{
    delete[] locations;
    delete[] codes;
    for (int i = 0; i < techCount; i++)   delete allTechs[i];
    for (int i = 0; i < ticketCount; i++) delete allTickets[i];
    for (int i = 0; i < cancelCount; i++) delete allCancels[i];
    delete[] allTechs;
    delete[] allTickets;
    delete[] allCancels;
}

void Scheduler::setOutputFile(const string& name)
{
    if (!name.empty())
        outputFile = name;
}

bool Scheduler::loadFile(const string& fileName)
{
    ifstream in(fileName.c_str());
    if (!in.is_open())
        return false;

    if (!(in >> numLocations))
    {
        cout << "Invalid input: incomplete location section" << endl;
        return false;
    }
    if (numLocations < 0)
    {
        cout << "Invalid input: negative location count" << endl;
        return false;
    }
    locations = new Location[numLocations];
    for (int i = 0; i < numLocations; i++)
    {
        string name;
        if (!(in >> name))
        {
            cout << "Invalid input: incomplete location list" << endl;
            return false;
        }
        locations[i] = Location(i + 1, name);
    }

    if (!(in >> numCodes))
    {
        cout << "Invalid input: incomplete problem code section" << endl;
        return false;
    }
    if (numCodes < 0)
    {
        cout << "Invalid input: negative problem code count" << endl;
        return false;
    }
    codes = new ProblemCode[numCodes];
    for (int i = 0; i < numCodes; i++)
    {
        char cat;
        int dur;
        if (!(in >> cat >> dur))
        {
            cout << "Invalid input: incomplete problem code record" << endl;
            return false;
        }
        if (cat != 'B' && cat != 'H')
        {
            cout << "Invalid input: problem code " << (i + 1)
                 << " has an invalid category" << endl;
            return false;
        }
        if (dur < 1)
        {
            cout << "Invalid input: problem code " << (i + 1)
                 << " has a non-positive duration" << endl;
            return false;
        }
        codes[i] = ProblemCode(i + 1, cat, dur);
    }

    if (!(in >> stCount >> gtCount))
    {
        cout << "Invalid input: incomplete technician section" << endl;
        return false;
    }
    if (stCount < 0 || gtCount < 0)
    {
        cout << "Invalid input: negative technician count" << endl;
        return false;
    }
    techCount = stCount + gtCount;
    allTechs = new Technician*[techCount];
    for (int i = 0; i < techCount; i++)
    {
        TechType tt = (i < stCount) ? TechType::ST : TechType::GT;
        allTechs[i] = new Technician(i + 1, tt);
        if (tt == TechType::ST) freeST.insert(allTechs[i]);
        else                    freeGT.insert(allTechs[i]);
    }

    if (!(in >> ticketCount))
    {
        cout << "Invalid input: incomplete request section" << endl;
        return false;
    }
    if (ticketCount < 0)
    {
        cout << "Invalid input: negative request count" << endl;
        return false;
    }
    allTickets = new Ticket*[ticketCount];
    for (int i = 0; i < ticketCount; i++)
        allTickets[i] = NULL;
    int lastQT = 0;
    for (int i = 0; i < ticketCount; i++)
    {
        string ty;
        int qt, rid, lid, pc, pr = 0;
        if (!(in >> ty >> qt >> rid >> lid >> pc))
        {
            cout << "Invalid input: incomplete request record" << endl;
            return false;
        }
        TicketType tt;
        if (ty == "NR")
            tt = TicketType::NR;
        else if (ty == "SR")
            tt = TicketType::SR;
        else if (ty == "UR")
        {
            tt = TicketType::UR;
            if (!(in >> pr))
            {
                cout << "Invalid input: incomplete request record" << endl;
                return false;
            }
        }
        else
        {
            cout << "Invalid input: request " << rid
                 << " has unknown type " << ty << endl;
            return false;
        }

        if (rid < 1)
        {
            cout << "Invalid input: request " << rid << " has a non-positive RID" << endl;
            return false;
        }
        if (qt < 1)
        {
            cout << "Invalid input: request " << rid << " has a non-positive QT" << endl;
            return false;
        }
        if (qt < lastQT)
        {
            cout << "Invalid input: request " << rid << " has an out-of-order QT" << endl;
            return false;
        }
        lastQT = qt;
        for (int j = 0; j < i; j++)
        {
            if (allTickets[j]->getRID() == rid)
            {
                cout << "Invalid input: request " << rid << " is a duplicate" << endl;
                return false;
            }
        }

        if (lid < 1 || lid > numLocations)
        {
            cout << "Invalid input: request " << rid << " has LID out of range" << endl;
            return false;
        }
        if (pc < 1 || pc > numCodes)
        {
            cout << "Invalid input: request " << rid << " has PC out of range" << endl;
            return false;
        }
        char cat = codes[pc - 1].getCategory();
        if ((tt == TicketType::SR && cat != 'H') || (tt != TicketType::SR && cat != 'B'))
        {
            cout << "Invalid input: request " << rid << " has the wrong problem category" << endl;
            return false;
        }
        if (tt == TicketType::UR && pr < 1)
        {
            cout << "Invalid input: request " << rid << " has a non-positive priority" << endl;
            return false;
        }

        allTickets[i] = new Ticket(rid, qt, lid, tt, pc, pr);
        allRequests.enqueue(allTickets[i]); 

        if (tt == TicketType::UR)      urCount++;
        else if (tt == TicketType::SR) srCount++;
        else                           nrCount++;

        if (codes[pc - 1].getCategory() == 'B') catBCount++;
        else                                    catHCount++;
    }

    if (!(in >> cancelCount))
    {
        cout << "Invalid input: incomplete cancellation section" << endl;
        return false;
    }
    if (cancelCount < 0)
    {
        cout << "Invalid input: negative cancellation count" << endl;
        return false;
    }
    allCancels = new CancelRequest*[cancelCount];
    for (int i = 0; i < cancelCount; i++)
        allCancels[i] = NULL;
    int lastCT = 0;
    for (int i = 0; i < cancelCount; i++)
    {
        int ct, rid;
        if (!(in >> ct >> rid))
        {
            cout << "Invalid input: incomplete cancellation record" << endl;
            return false;
        }
        if (rid < 1)
        {
            cout << "Invalid input: cancellation record has a non-positive RID" << endl;
            return false;
        }
        if (ct < 1)
        {
            cout << "Invalid input: cancellation record for request " << rid
                 << " has a non-positive CT" << endl;
            return false;
        }
        if (ct < lastCT)
        {
            cout << "Invalid input: cancellation record for request " << rid
                 << " has an out-of-order CT" << endl;
            return false;
        }
        lastCT = ct;
        allCancels[i] = new CancelRequest(rid, ct);
        cancelQ.enqueue(allCancels[i]);
    }
    return true;
}

Ticket* Scheduler::getTicketByRID(int rid)
{
    for (int i = 0; i < ticketCount; i++)
    {
        if (allTickets[i]->getRID() == rid)
            return allTickets[i];
    }
    return NULL;
}


void Scheduler::completeDue(int t)
{
    Technician* tech = NULL;
    int rid = 0, ft = 0;
    while (busyTechs.getNextFinish(tech, rid, ft) && ft == t)
    {
        busyTechs.removeNextFinish(tech, rid, ft);
        Ticket* ticket = getTicketByRID(rid);
        ticket->setStatus(TicketStatus::COMPLETED);
        tech->addBusyTime(t - ticket->getAT());
        locations[ticket->getLID() - 1].addCompleted();
        finished.append(ticket); 
        if (tech->getType() == TechType::ST) freeST.insert(tech);
        else                                 freeGT.insert(tech);
    }
}


void Scheduler::releaseRequests(int t)
{
    Ticket* ticket = NULL;
    while (!allRequests.isEmpty())
    {
        allRequests.peek(ticket);
        if (ticket->getQT() > t)
            break;
        allRequests.dequeue(ticket);
        ticket->setStatus(TicketStatus::WAITING);
        locations[ticket->getLID() - 1].addTicket();

        if (ticket->getType() == TicketType::UR)      urQ.insert(ticket);
        else if (ticket->getType() == TicketType::SR) srQ.enqueue(ticket);
        else                                          nrQ.enqueue(ticket);
    }
}


void Scheduler::processCancellations(int t)
{
    CancelRequest* cancel = NULL;
    while (!cancelQ.isEmpty())
    {
        cancelQ.peek(cancel);
        if (cancel->getCT() > t)
            break;
        cancelQ.dequeue(cancel);

        Ticket* ticket = getTicketByRID(cancel->getRID());
        if (ticket == NULL)                                    continue; 
        if (ticket->getStatus() == TicketStatus::PENDING)      continue; 
        if (ticket->getType() != TicketType::NR)               continue; 
        if (ticket->getStatus() == TicketStatus::COMPLETED)    continue; 
        if (ticket->getStatus() == TicketStatus::CANCELLED)    continue; 

        if (ticket->getStatus() == TicketStatus::WAITING)
        {
            if (nrQ.removeByID(ticket->getRID()) != NULL)
            {
                ticket->setStatus(TicketStatus::CANCELLED);
                cancelled.append(ticket);
            }
        }
        else if (ticket->getStatus() == TicketStatus::ASSIGNED)
        {
            Technician* tech = NULL;
            int ft = 0;
            if (busyTechs.removeByTicketID(ticket->getRID(), tech, ft))
            {
                ticket->setStatus(TicketStatus::CANCELLED);
                tech->addBusyTime(t - ticket->getAT());
                if (tech->getType() == TechType::ST) freeST.insert(tech);
                else                                 freeGT.insert(tech);
                cancelled.append(ticket);
            }
        }
    }
}

void Scheduler::startService(Ticket* ticket, Technician* tech, int t)
{
    int duration = codes[ticket->getPC() - 1].getDuration();
    ticket->setAT(t);                     
    ticket->setST(t);
    ticket->setFT(t + duration);
    ticket->setTID(tech->getID());
    ticket->setStatus(TicketStatus::ASSIGNED);
    busyTechs.insert(tech, ticket->getRID(), ticket->getFT());
}


void Scheduler::assignTickets(int t)
{
    Ticket* ticket = NULL;

    while (urQ.peek(ticket))
    {
        Technician* tech = NULL;
        if (!freeGT.isEmpty())      tech = freeGT.removeMin();
        else if (!freeST.isEmpty()) tech = freeST.removeMin();
        else                        break; 

        urQ.removeHighest(ticket);
        startService(ticket, tech, t);
    }

    while (!srQ.isEmpty() && !freeST.isEmpty())
    {
        ticket = srQ.dequeue();
        Technician* tech = freeST.removeMin();
        startService(ticket, tech, t);
    }

    while (!nrQ.isEmpty() && !freeGT.isEmpty())
    {
        ticket = nrQ.dequeue();
        Technician* tech = freeGT.removeMin();
        startService(ticket, tech, t);
    }
}


bool Scheduler::shouldStop()
{
    if (!allRequests.isEmpty() || !cancelQ.isEmpty())
        return false;
    if (!busyTechs.isEmpty())
        return false;
    if (urQ.isEmpty() && srQ.isEmpty() && nrQ.isEmpty())
        return true;

    if (!urQ.isEmpty() && (gtCount > 0 || stCount > 0)) return false;
    if (!nrQ.isEmpty() && gtCount > 0)                  return false;
    if (!srQ.isEmpty() && stCount > 0)                  return false;
    return true;
}


void Scheduler::printStatus(int t)
{
    cout << "Minute: " << t << endl;

    cout << "Waiting UR (priority, QT, RID): ";
    if (urQ.isEmpty())
        cout << "none";
    for (int i = 0; i < urQ.size(); i++)
    {
        if (i > 0) cout << " ";
        cout << urQ.getAt(i)->getRID();
    }
    cout << endl;

    cout << "Waiting SR (FCFS): ";
    if (srQ.isEmpty())
        cout << "none";
    for (int i = 0; i < srQ.size(); i++)
    {
        if (i > 0) cout << " ";
        cout << srQ.getAt(i)->getRID();
    }
    cout << endl;

    cout << "Waiting NR (FCFS): ";
    if (nrQ.isEmpty())
        cout << "none";
    for (int i = 0; i < nrQ.size(); i++)
    {
        if (i > 0) cout << " ";
        cout << nrQ.getAt(i)->getRID();
    }
    cout << endl;

    cout << "Available technicians: ST=" << freeST.size()
         << " GT=" << freeGT.size() << endl;

    cout << "Working technicians:" << endl;
    for (int i = 0; i < techCount; i++)
    {
        int rid = 0, ft = 0;
        if (!busyTechs.getTicketByTechID(allTechs[i]->getID(), rid, ft))
            continue;
        Ticket* ticket = getTicketByRID(rid);
        if (ticket == NULL)
            continue;
        cout << " " << (allTechs[i]->getType() == TechType::ST ? "ST" : "GT")
             << " " << allTechs[i]->getID()
             << " -> " << ticket->getTypeName() << " " << ticket->getRID()
             << " | " << locations[ticket->getLID() - 1].getName()
             << " | PC " << ticket->getPC()
             << " (" << codes[ticket->getPC() - 1].getCategory() << ")"
             << " | ST " << ticket->getST()
             << " | FT " << ticket->getFT() << endl;
    }

    cout << "Completed (FT, RID order): ";
    if (finished.isEmpty())
        cout << "none";
    for (int i = 0; i < finished.size(); i++)
    {
        if (i > 0) cout << " ";
        cout << finished.getAt(i)->getRID();
    }
    cout << endl;

    cout << "Accepted cancellations: " << cancelled.size() << " [";
    for (int i = 0; i < cancelled.size(); i++)
    {
        if (i > 0) cout << ", ";
        cout << cancelled.getAt(i)->getRID();
    }
    cout << "]" << endl;
}


bool Scheduler::writeOutput(int t)
{
    ofstream out(outputFile.c_str());
    if (!out.is_open())
    {
        cout << "Could not create file: " << outputFile << endl;
        return false;
    }

    out << "FT RID QT WT ST AT TID LID" << endl;
    for (int i = 0; i < finished.size(); i++)
    {
        Ticket* ticket = finished.getAt(i);
        out << ticket->getFT() << " "
            << ticket->getRID() << " "
            << ticket->getQT() << " "
            << (ticket->getST() - ticket->getQT()) << " "
            << ticket->getST() << " "
            << ticket->getAT() << " "
            << ticket->getTID() << " "
            << ticket->getLID() << endl;
    }
    out << endl;

    int completedCount = finished.size();
    int sumWT = 0;
    int sumRT = 0;
    int doneNR = 0, doneSR = 0, doneUR = 0;
    int doneB = 0, doneH = 0;
    for (int i = 0; i < completedCount; i++)
    {
        Ticket* ticket = finished.getAt(i);
        sumWT += ticket->getST() - ticket->getQT();
        sumRT += ticket->getFT() - ticket->getQT();
        if (ticket->getType() == TicketType::NR)      doneNR++;
        else if (ticket->getType() == TicketType::SR) doneSR++;
        else                                          doneUR++;
        if (codes[ticket->getPC() - 1].getCategory() == 'B') doneB++;
        else                                                  doneH++;
    }

    int totalBusy = 0;
    for (int i = 0; i < techCount; i++)
        totalBusy += allTechs[i]->getBusyTime();

    double avgWT = (completedCount > 0) ? (double)sumWT / completedCount : 0.0;
    double avgRT = (completedCount > 0) ? (double)sumRT / completedCount : 0.0;
    double avgBusy = (techCount > 0) ? (double)totalBusy / techCount : 0.0;
    double util = (techCount > 0 && t > 0) ? 100.0 * totalBusy / (techCount * t) : 0.0;

    out << fixed << setprecision(2);
    out << "Requests: " << ticketCount
        << " [NR: " << nrCount << ", SR: " << srCount << ", UR: " << urCount << "]" << endl;
    out << "Completed: " << completedCount
        << " [NR: " << doneNR << ", SR: " << doneSR << ", UR: " << doneUR << "]" << endl;
    out << "Cancelled: " << cancelled.size() << endl;
    out << "Locations: " << numLocations << endl;
    out << "Technicians: " << techCount
        << " [Specialist: " << stCount << ", General: " << gtCount << "]" << endl;
    out << "Average waiting time: " << avgWT << endl;
    out << "Average resolution time: " << avgRT << endl;
    out << "Average busy time: " << avgBusy << endl;
    out << "Simulation time: " << t << endl;
    out << "Average utilisation: " << util << "%" << endl;
    out << endl;
    out << "Individual busy times: ";
    if (techCount == 0)
        out << "none";
    for (int i = 0; i < techCount; i++)
    {
        out << "technician " << allTechs[i]->getID()
            << " = " << allTechs[i]->getBusyTime();
        if (i < techCount - 1) out << "; ";
    }
    out << ". Total = " << totalBusy << " minutes." << endl;

    out << "Tickets by location: ";
    for (int i = 0; i < numLocations; i++)
    {
        if (i > 0) out << ", ";
        out << locations[i].getName() << " = " << locations[i].getNumTickets();
    }
    out << endl;
    out << "Completed by location: ";
    for (int i = 0; i < numLocations; i++)
    {
        if (i > 0) out << ", ";
        out << locations[i].getName() << " = " << locations[i].getNumCompleted();
    }
    out << endl;
    out << "Tickets by category: B = " << catBCount << ", H = " << catHCount << endl;
    out << "Completed by category: B = " << doneB << ", H = " << doneH << endl;

    out.close();
    return true;
}

void Scheduler::run(bool interactive)
{
    cout << endl;
    if (!interactive)
    {
        cout << "Silent Mode" << endl;
        cout << "Simulation Starts..." << endl;
    }

    int t = 1;
    while (true)
    {
        completeDue(t);           
        releaseRequests(t);      
        processCancellations(t);  
        assignTickets(t);        

        if (interactive)
            printStatus(t);       

        if (shouldStop())
            break;

        if (interactive)
        {
            cout << "Press Enter to advance to the next minute." << endl;
            cin.get();
        }
        t++;
    }

    bool ok = writeOutput(t);
    cout << endl;
    if (ok)
        cout << "Simulation ends, Output file created." << endl;
}
