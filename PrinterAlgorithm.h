#ifndef PRINTER_ALGORITHM_H
#define PRINTER_ALGORITHM_H

#include <iostream>
#include <string>
#include <vector>
#include "Job.h"

using namespace std;

class Printer {
private:
    Job currentPrintJob;

    int completedJobs = 0;
    int totalJobs = 0;
    int iterations = 0;

    static const int QUEUE_SLOTS = 4;
    int s = 1; // 1 = FREE, 0 = BUSY

public:

    Printer() {
        completedJobs = 0;
        totalJobs = 0;
        iterations = 0;
        s = 1;
    } 

    void visualizationSync(vector<Job> jobs, int n, int s){
        string status;
        if (s == 1){
            status = "[FREE] ";
        } else {
            status = "#" + to_string(currentPrintJob.getJobId()) + " " + currentPrintJob.getUserName().substr(0, 4);
        }

        cout << "Iteration " << n << ":" << endl;
        cout << "┌─────────────┐" << endl;
        cout << "│   Printer   │   FLAG: s=" << s << endl;
        cout << "│   "<< status << "   │   Required Time: " << currentPrintJob.getJobTime() << endl;
        cout << "└─────────────┘" << endl;
        cout << "Blocked / Waiting queue" << endl;
        cout << "┌───────────┬───────────┬───────────┬───────────┐" << endl;
        
        cout << "│";
        for (int i = 0; i < 4; ++i) {
            if (i < jobs.size() && jobs[i].getArrivalTime() <= n) {
                cout << "  #" << jobs[i].getJobId() << " " << jobs[i].getUserName().substr(0, 4) << "  │";
            } else {
                cout << "  [EMPTY]  │";
            }
        }
        cout << endl;
        cout << "└───────────┴───────────┴───────────┴───────────┘" << endl;
        cout << "[ENTER go to the next iteration]" << endl << endl;
    }
//     Iteration 0
    // ┌─────────────┐   
    // │   Printer   │  
    // │    Empty    │  
    // │  FLAG: s=1  │  
    // └─────────────┘      
    // Blocked / Waiting queue
    // ┌───────────┬───────────┬───────────┬───────────┐
    // │  #3 Raju  │  [EMPTY]  │  [EMPTY]  │  [EMPTY]  │
    // └───────────┴───────────┴───────────┴───────────┘
    // [ENTER go to the next iteration]

    Printer synchronized(vector<Job> jobs) {
        currentPrintJob = Job();
        iterations = 0;
        completedJobs = 0;
        totalJobs = jobs.size();
        s = 1;

        banner("SEMAPHORE", jobs[0].getUserName());
        visualizationSync(jobs, 0, s);
        string enter;
        getline(cin, enter); // Wait for Enter
        
        iterations++;

        while (!jobs.empty() && currentPrintJob.getJobTime() > -1) {
            if (s == 1){
                s = 0;
                currentPrintJob = jobs.front();
                jobs.erase(jobs.begin());
                
                currentPrintJob.deductJobTime();
                visualizationSync(jobs, iterations, s);
            } else {
                currentPrintJob.deductJobTime();
                if (currentPrintJob.getJobTime() > -1){
                    visualizationSync(jobs, iterations, s);
                }
                else {
                    s = 1;
                    currentPrintJob = Job();
                    ++completedJobs;
                    visualizationSync(jobs, iterations, s);
                }
                    
            }
            ++iterations;
            getline(cin, enter); // Wait for Enter
        } 
        return Printer();
    } 

    void printJobHistory(const string& label, const vector<Job>& jobs) {
        cout << label;
        if (jobs.empty()) {
            cout << "None";
        } else {
            for (const Job& job : jobs) {
                cout << "#" << job.getJobId() << " " << job.getUserName()
                     << " (" << job.getDocumentName() << ") " << endl;
            }
        }
        cout << endl;
    }

    void visualizationUnSync(const vector<Job>& req, const vector<Job>& miss,
                             const vector<Job>& completedHistory, int n, int i) {
        string status;
        if (i == 0){
            status = "[FREE] ";
        } else {
            status = "#" + to_string(currentPrintJob.getJobId()) + " " + currentPrintJob.getUserName().substr(0, 4);
        }

        string isInturrupted = "";
        if (i == 2){
            isInturrupted = "inturrupted";
        }
        else{
            isInturrupted = "";
        }
        

        cout << "Iteration " << n << ":" << endl;
        cout << "┌─────────────┐" << endl;
        cout << "│   Printer   │   " << isInturrupted << endl;
        cout << "│   "<< status << "   │   Required Time: " << currentPrintJob.getJobTime() << endl;
        cout << "└─────────────┘" << endl;
        printJobHistory("Jobs requested: ", req);
        printJobHistory("Jobs completed: ", completedHistory);
        printJobHistory("Jobs missed / interrupted: ", miss);
        cout << "[ENTER go to the next iteration]" << endl << endl;
    }

    Printer unSynchronized(vector<Job> jobs) {
        currentPrintJob = Job();
        iterations = 0;
        completedJobs = 0;
        totalJobs = jobs.size();

        if (jobs.empty()) {
            return Printer();
        }

        vector<Job> requested;
        vector<Job> missed;
        vector<Job> completed;

        banner("NO SEMAPHORE", jobs[0].getUserName());
        // visualizationUnSync(requested, missed, completed, 0, 0);
        
        string enter;
        // getline(cin, enter); // Wait for Enter

        while (!jobs.empty() || currentPrintJob.getJobTime() > 0) {
            ++iterations;

            vector<Job> arrivals;
            while (!jobs.empty() && jobs.front().getArrivalTime() <= iterations) {
                arrivals.push_back(jobs.front());
                requested.push_back(jobs.front());
                jobs.erase(jobs.begin());
            }

            const bool wasBusy = currentPrintJob.getJobTime() > 0;
            int mode = wasBusy ? 1 : 0;

            if (!arrivals.empty()) {
                if (wasBusy) {
                    missed.push_back(currentPrintJob);
                }

                for (size_t i = 0; i + 1 < arrivals.size(); ++i) {
                    missed.push_back(arrivals[i]);
                }

                currentPrintJob = arrivals.back();
                mode = (wasBusy || arrivals.size() > 1) ? 2 : 1;
            }

            if (currentPrintJob.getJobTime() > 0) {
                currentPrintJob.deductJobTime();
                if (currentPrintJob.getJobTime() == 0) {
                    completed.push_back(currentPrintJob);
                    completedJobs++;
                }
            }

            visualizationUnSync(requested, missed, completed, iterations, mode);
            if (!jobs.empty() || currentPrintJob.getJobTime() > 0) {
                getline(cin, enter); // Wait for Enter
            }

            if (currentPrintJob.getJobTime() == 0) {
                currentPrintJob = Job();
            }
            // iterations++;
        }
        
        visualizationUnSync(requested, missed, completed, 0, 0);
        return Printer();
    }

    void banner(string mode, string first) {
        cout << "\n╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "║  MODE : " << mode << "  │  1ST ARRIVED: " << first << endl;
        cout << "╚══════════════════════════════════════════════════════════════════════════════╝\n";
    }
};

#endif