#include <iostream>
#include <string>
#include "Scheduler.h"
using namespace std;

int main() {
    scheduler sim;
    string fileName;
    string outName;
    char mode;

    cout << "University IT Support System" << endl;
    cout << "Choose mode [I=Interactive, A=Automated]: ";
    cin >> mode;
    cout << "Input file name: ";
    cin >> fileName;
    cout << "Output file name: ";
    cin >> outName;
    cin.ignore(100, '\n'); 

    if(!sim.loadFile(fileName)) {
        cout << "Failed to load input file." << fileName << endl;
        return 1;
    }

    sim.setOutputFile(outName);
    sim.run(mode == 'I' || mode == 'i');
    return 0;
}