#include <iostream>
#include "Job.h"
#include "PrinterAlgorithm.h"

using namespace std;

void printMenu(int count) {
    cout << endl
         << "╔══════════════════════════════════════════════════════════════════════════════╗\n"
         << "║                          UNIVERSITY PRINTING SYSTEM                          ║\n"
         << "╠══════════════════════════════════════════════════════════════════════════════╣\n"
         << "║   [1]  Run WITHOUT Semaphore                                                 ║\n"
         << "║   [2]  Run WITH Semaphore                                                    ║\n"
         << "║   [3]  Add Custom Print Request                                              ║\n"
         << "║   [4]  How it works                                                          ║\n"
         << "║   [0]  Exit                                                                  ║\n"
         << "╠══════════════════════════════════════════════════════════════════════════════╣\n"
         << "║   Jobs Loaded: " << count << "   │   Printer: 1                              \n"
         << "╚══════════════════════════════════════════════════════════════════════════════╝\n"
         << "  Select option > ";
}

void HIW(){
    cout << endl
         << "╔══════════════════════════════════════════════════════════════════════════════╗\n"
         << "║                          UNIVERSITY PRINTING SYSTEM                          ║\n"
         << "╠══════════════════════════════════════════════════════════════════════════════╣\n"
         << "║   > This simulation is using preload data set                                ║\n"
         << "║   > Feel free to add your own print requests by selecting option [3]         ║\n"
         << "║   > Arrival time and required time are set randomly for each execution       ║\n"
         << "║   > rerun the program to see different outcomes & arrangements               ║\n"
         << "╚══════════════════════════════════════════════════════════════════════════════╝\n"
         << "  Enter to continue... ";
}

int main() {
    Job handler;
    handler.loadJobsSample();

    Printer printer1;

    int choice = -1;
    while (choice != 0) {
        printMenu(handler.getJobCount());

        if (!(cin >> choice)) break;
        cin.ignore();

        if (choice == 1) {
            printer1.unSynchronized(handler.getJobs());
        } else if (choice == 2) {
            printer1.synchronized(handler.getJobs());
        } else if (choice == 3) {
            string user, doc;
            cout << "  User: "; getline(cin, user);
            cout << "  Doc : "; getline(cin, doc);
            cin.ignore();
            handler.submitRequest(user, doc);
        } else if (choice == 4) {
           HIW();
           string enter;
           getline(cin, enter); // Wait for Enter
        }   
        else{
            cout << "Exiting..." << endl;
            choice = 0;
        }
    }
    return 0;
}