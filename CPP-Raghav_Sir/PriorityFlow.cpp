
/*
 * PriorityFlow v1.0
 * Adaptive Task Scheduling Engine
 * Author: Deep Datta Chaudhury
 * Standard: C++17
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <chrono>
#include <string>

using namespace std;
using Clock = chrono::steady_clock;

struct Task {
    int id;
    string name;
    int priority;
    int duration;
    Clock::time_point arrival;

    double score() const {
        double waitingTime =
            chrono::duration<double>(
                Clock::now() - arrival
            ).count();

        return priority * 10.0
             + waitingTime * 0.5
             - duration * 0.2;
    }
};

class PriorityFlow {
private:
    vector<Task> tasks;
    int nextId = 1;
    int completed = 0;
    long long totalDuration = 0;

public:
    void addTask(const string& name,
                 int priority, int duration) {

        if (name.empty() || priority < 1 ||
            priority > 10 || duration <= 0) {
            cout << "[ERROR] Invalid task details.\n";
            return;
        }

        tasks.push_back({
            nextId++, name, priority,
            duration, Clock::now()
        });

        cout << "[OK] Task successfully scheduled.\n";
    }

    void executeNext() {
        if (tasks.empty()) {
            cout << "[INFO] No pending tasks.\n";
            return;
        }

        auto best = max_element(
            tasks.begin(), tasks.end(),
            [](const Task& a, const Task& b) {
                return a.score() < b.score();
            }
        );

        cout << "\nExecuting: " << best->name << '\n';
        cout << "Priority: " << best->priority << '\n';

        cout << "[";

        for (int i = 0; i < 20; ++i)
            cout << "=";

        cout << "] 100%\n";

        totalDuration += best->duration;
        ++completed;

        cout << "[SUCCESS] Task completed (simulated).\n";

        tasks.erase(best);
    }

    void displayTasks() const {
        if (tasks.empty()) {
            cout << "[INFO] Task queue is empty.\n";
            return;
        }

        vector<Task> sorted = tasks;

        // Freeze the timestamp for consistent sorting.
        auto now = Clock::now();

        auto scoreAt = [now](const Task& task) {
            double wait = chrono::duration<double>(
                now - task.arrival
            ).count();

            return task.priority * 10.0
                 + wait * 0.5
                 - task.duration * 0.2;
        };

        stable_sort(
            sorted.begin(), sorted.end(),
            [&](const Task& a, const Task& b) {
                return scoreAt(a) > scoreAt(b);
            }
        );

        cout << "\n========== TASK QUEUE ==========\n";

        cout << left
             << setw(6)  << "ID"
             << setw(26) << "Task"
             << setw(12) << "Priority"
             << setw(12) << "Duration"
             << "Score\n";

        cout << string(66, '-') << '\n';

        for (const auto& task : sorted) {
            cout << left
                 << setw(6)  << task.id
                 << setw(26) << task.name.substr(0, 24)
                 << setw(12) << task.priority
                 << setw(12) << task.duration
                 << fixed << setprecision(2)
                 << scoreAt(task) << '\n';
        }
    }

    void cancelTask(int id) {
        auto it = find_if(
            tasks.begin(), tasks.end(),
            [id](const Task& task) {
                return task.id == id;
            }
        );

        if (it == tasks.end()) {
            cout << "[ERROR] Task not found.\n";
            return;
        }

        tasks.erase(it);
        cout << "[OK] Task cancelled.\n";
    }

    void analytics() const {
        double average = completed > 0
            ? static_cast<double>(totalDuration) / completed
            : 0.0;

        cout << "\n======= SYSTEM ANALYTICS =======\n";
        cout << "Pending tasks   : " << tasks.size() << '\n';
        cout << "Completed tasks : " << completed << '\n';
        cout << "Workload handled: " << totalDuration << "s\n";
        cout << "Average duration: "
             << fixed << setprecision(2)
             << average << "s\n";
    }
};

int main() {
    PriorityFlow scheduler;

    cout << "================================\n";
    cout << "       PRIORITYFLOW v1.0\n";
    cout << "   Adaptive Scheduling Engine\n";
    cout << "================================\n";

    while (true) {
        cout << "\n1. Add task\n";
        cout << "2. Execute next task\n";
        cout << "3. View task queue\n";
        cout << "4. Cancel task\n";
        cout << "5. System analytics\n";
        cout << "6. Exit\n";
        cout << "\nSelect option: ";

        int choice;

        if (!(cin >> choice))
            break;

        switch (choice) {
            case 1: {
                string name;
                int priority, duration;

                cout << "Task name: ";
                getline(cin >> ws, name);

                cout << "Priority (1-10): ";
                if (!(cin >> priority))
                    return 1;

                cout << "Estimated duration (seconds): ";
                if (!(cin >> duration))
                    return 1;

                scheduler.addTask(
                    name, priority, duration
                );
                break;
            }

            case 2:
                scheduler.executeNext();
                break;

            case 3:
                scheduler.displayTasks();
                break;

            case 4: {
                int id;
                cout << "Enter task ID: ";

                if (!(cin >> id))
                    return 1;

                scheduler.cancelTask(id);
                break;
            }

            case 5:
                scheduler.analytics();
                break;

            case 6:
                cout << "PriorityFlow shutting down.\n";
                return 0;

            default:
                cout << "[ERROR] Invalid option.\n";
        }
    }

    return 0;
}
