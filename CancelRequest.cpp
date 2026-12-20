#include "CancelRequest.h"
using namespace std;
CancelRequest::CancelRequest(int rid, int ct)
{
    RID = rid;
    CT = ct;
}
int CancelRequest::getRID() { return RID; }
int CancelRequest::getCT() { return CT; }
ostream& operator<<(ostream& out, CancelRequest& r)
{
    out << "[Cancel RID: " << r.getRID() << " | CT: " << r.getCT() << "]";
    return out;
}
