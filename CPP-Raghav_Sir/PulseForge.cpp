
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>
#include <string>
using namespace std;

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion = 0;
    int waiting = 0;
    int turnaround = 0;
};

class PulseForge {
private:
    vector<Process> processes;

public:
    void addProcess(int id, int arrival, int burst) {
        processes.push_back({id, arrival, burst, burst});
    }

    void execute() {
        if (processes.empty()) {
            cout << "No processes available.\n";
            return;
        }

        vector<Process> jobs = processes;
        int n = jobs.size();
        int currentTime = 0;
        int completed = 0;

        cout << "\n========== EXECUTION LOG ==========\n";

        while (completed < n) {
            int selected = -1;

            for (int i = 0; i < n; i++) {
                if (jobs[i].arrival <= currentTime &&
                    jobs[i].remaining > 0) {

                    if (selected == -1 ||
                        jobs[i].remaining < jobs[selected].remaining) {
                        selected = i;
                    }
                }
            }

            if (selected == -1) {
                currentTime++;
                continue;
            }

            cout << "Time " << setw(3) << currentTime
                 << " | CPU -> Process P" << jobs[selected].id << '\n';

            jobs[selected].remaining--;
            currentTime++;

            if (jobs[selected].remaining == 0) {
                jobs[selected].completion = currentTime;
                jobs[selected].turnaround =
                    currentTime - jobs[selected].arrival;

                jobs[selected].waiting =
                    jobs[selected].turnaround - jobs[selected].burst;

                completed++;
            }
        }

        displayReport(jobs);
    }

    void displayReport(const vector<Process>& jobs) {
        double avgWaiting = 0;
        double avgTurnaround = 0;

        cout << "\n========== PERFORMANCE REPORT ==========\n";

        cout << left
             << setw(10) << "Process"
             << setw(12) << "Arrival"
             << setw(10) << "Burst"
             << setw(14) << "Completion"
             << setw(12) << "Waiting"
             << "Turnaround\n";

        for (const auto& p : jobs) {
            cout << left
                 << setw(10) << ("P" + to_string(p.id))
                 << setw(12) << p.arrival
                 << setw(10) << p.burst
                 << setw(14) << p.completion
                 << setw(12) << p.waiting
                 << p.turnaround << '\n';

            avgWaiting += p.waiting;
            avgTurnaround += p.turnaround;
        }

        cout << fixed << setprecision(2);

        cout << "\nAverage Waiting Time: "
             << avgWaiting / jobs.size();

        cout << "\nAverage Turnaround Time: "
             << avgTurnaround / jobs.size();

        cout << "\nCPU Utilization: "
             << "100% (excluding idle time in this workload report)\n";
    }
};

int main() {
    PulseForge simulator;
    int count;

    cout << "====================================\n";
    cout << "         PULSEFORGE v1.0\n";
    cout << "      CPU Scheduling Simulator\n";
    cout << "====================================\n";

    cout << "Enter number of processes: ";

    if (!(cin >> count) || count <= 0 || count > 1000) {
        cout << "Invalid process count.\n";
        return 1;
    }

    for (int i = 0; i < count; i++) {
        int arrival, burst;

        cout << "\nProcess P" << i + 1 << '\n';

        cout << "Arrival Time: ";
        if (!(cin >> arrival) || arrival < 0) {
            cout << "Invalid arrival time.\n";
            return 1;
        }

        cout << "Burst Time: ";
        if (!(cin >> burst) || burst <= 0) {
            cout << "Invalid burst time.\n";
            return 1;
        }

        simulator.addProcess(i + 1, arrival, burst);
    }

    simulator.execute();

    cout << "\n\nPulseForge simulation completed.\n";

    return 0;
}
