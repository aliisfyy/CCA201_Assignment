#ifndef JOB_H
#define JOB_H

#include <iostream>
#include <string>
#include <random>

using namespace std;

class Job {
private:
    int jobId;
    string userName;
    string documentName;
    int arrivalTime;
    int jobTime;

    inline static int nextJobId = 0;
    inline static vector<Job> jobs{};

public:
    Job(string u, string d, int a, int j) { 
        jobId = ++nextJobId;
        userName = u;
        documentName = d;
        arrivalTime = a;
        jobTime = j;
    }

    Job () { 
        jobId = 0;
        userName = "";
        documentName = "";
        arrivalTime = 0;
        jobTime = 0;
    }

    void reset() {
        nextJobId = 1;
        jobs.clear();
    }

    bool submitRequest(const string& user, const string doc) {
        if (user.empty() || doc.empty()) return false;
        
        static mt19937 rng(random_device{}());
        static uniform_int_distribution<int> arrivalDist(1, 7);
        static uniform_int_distribution<int> jobTimeDist(1, 3);
        int arr = arrivalDist(rng);
        int time = jobTimeDist(rng);

        jobs.push_back(Job(user, doc, arr, time));
        sortJobs();
        return true;
    }

    void loadJobsSample() {
        reset();
        submitRequest("Alis",  "OS_Lab3.pdf");
        submitRequest("Mail",  "Thesis_Draft.pdf");
        submitRequest("Raju", "Slides_Wk9.pdf");
        submitRequest("Siti", "Poster_Spec.pdf");
        submitRequest("Dani",  "Quiz_Key.pdf");
        // submitRequest("Kamal", "Assignment.pdf");
        // submitRequest("Kasim", "CCA202.pdf");
        // submitRequest("Abu", "Report.pdf");
        // submitRequest("Adam", "Lab3.pdf");
        // submitRequest("Hana", "Proposal.pdf");
    }

    vector<Job>& getJobs() {
        return jobs;
    }

    int getJobCount() {
        return nextJobId - 1;
    }

    void sortJobs() {
        for (size_t i = 0; i < jobs.size(); ++i) {
            for (size_t j = i + 1; j < jobs.size(); ++j) {
                if (jobs[j].arrivalTime < jobs[i].arrivalTime ||
                    (jobs[j].arrivalTime == jobs[i].arrivalTime && jobs[j].jobId < jobs[i].jobId)) {
                    swap(jobs[i], jobs[j]);
                }
            }
        }
    }

    void deductJobTime() {
            --jobTime;
    }

    string getUserName() const { return userName; }
    string getDocumentName() const { return documentName; }
    int getArrivalTime() const { return arrivalTime; }
    int getJobTime() const { return jobTime; }
    int getJobId() const { return jobId; }
};

#endif