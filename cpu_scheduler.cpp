// CPU Scheduling Algorithm Simulator and Evaluator
// CSE325 (Operating System) - East West University
// Sams Bin Shahadat

#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <climits>
#include <limits>
using namespace std;

struct Process {
    int pid, arrival, burst, remaining, priority;
    int waiting;
};

struct Gantt {
    int pid, start, end;   // pid = -1 means CPU is idle
};

// reads one integer, asks again if the user types something wrong
int readInt(const string &msg, int minVal) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= minVal) return x;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  Invalid input, please enter a number >= " << minVal << ".\n";
    }
}

class CPUScheduler {
    vector<Process> processes;
    vector<Gantt> gantt;

    // adds a block to the gantt chart, joins it with the last one if same process
    void addBlock(int pid, int start, int end) {
        if (!gantt.empty() && gantt.back().pid == pid && gantt.back().end == start)
            gantt.back().end = end;
        else
            gantt.push_back({pid, start, end});
    }

public:
    void clearProcesses() { processes.clear(); gantt.clear(); }

    void addProcess(int pid, int at, int bt, int prio = 0) {
        processes.push_back({pid, at, bt, bt, prio, 0});
    }

    void reset() {
        gantt.clear();
        for (auto &p : processes) {
            p.remaining = p.burst;
            p.waiting = 0;
        }
    }

    void displayStats(const string &algo) {
        double avgWT = 0;
        cout << "\n=========================================\n";
        cout << " Results for " << algo << " Scheduling\n";
        cout << "=========================================\n";
        cout << " Process  Arrival  Burst  Waiting\n";
        cout << "-----------------------------------------\n";

        // show in P1, P2, P3 order
        vector<Process> sorted = processes;
        sort(sorted.begin(), sorted.end(), [](const Process &a, const Process &b) {
            return a.pid < b.pid;
        });

        for (auto &p : sorted) {
            cout << " P" << left << setw(7) << p.pid << right
                 << setw(7) << p.arrival
                 << setw(7) << p.burst
                 << setw(9) << p.waiting << "\n";
            avgWT += p.waiting;
        }

        int n = processes.size();
        cout << "-----------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << " Avg Waiting Time : " << avgWT / n << "\n";
    }

    void displayGantt() {
        const int W = 6;   // every box is the same width so the times line up
        cout << "\nGantt Chart:\n";
        string line(gantt.size() * W + 1, '-');
        cout << line << "\n|";
        for (auto &g : gantt) {
            string label = (g.pid == -1 ? "IDLE" : "P" + to_string(g.pid));
            int space = W - 1 - (int)label.size();
            int l = space / 2, r = space - l;
            cout << string(l, ' ') << label << string(r, ' ') << "|";
        }
        cout << "\n" << line << "\n";
        cout << left << setw(W) << gantt.front().start;
        for (auto &g : gantt) cout << setw(W) << g.end;
        cout << right << "\n";
    }

    void runFCFS() {
        reset();
        // stable_sort keeps input order when two processes arrive at the same time
        stable_sort(processes.begin(), processes.end(), [](const Process &a, const Process &b) {
            return a.arrival < b.arrival;
        });

        int time = 0;
        for (auto &p : processes) {
            if (time < p.arrival) {
                addBlock(-1, time, p.arrival);
                time = p.arrival;
            }
            addBlock(p.pid, time, time + p.burst);
            p.waiting = time - p.arrival;
            time += p.burst;
        }
        displayStats("FCFS");
        displayGantt();
    }

    void runSJF() {
        reset();
        int time = 0, done = 0, n = processes.size();
        vector<int> finished(n, 0);

        while (done < n) {
            int idx = -1;
            for (int i = 0; i < n; i++) {
                if (finished[i] || processes[i].arrival > time) continue;
                if (idx == -1
                    || processes[i].burst < processes[idx].burst
                    || (processes[i].burst == processes[idx].burst && processes[i].arrival < processes[idx].arrival))
                    idx = i;
            }
            if (idx == -1) { addBlock(-1, time, time + 1); time++; continue; }
            Process &p = processes[idx];
            addBlock(p.pid, time, time + p.burst);
            p.waiting = time - p.arrival;
            time += p.burst;
            finished[idx] = 1; done++;
        }

        displayStats("SJF (Non-Preemptive)");
        displayGantt();
    }

    void runRoundRobin(int q) {
        reset();
        queue<int> ready;
        int n = processes.size(), time = 0, done = 0;
        vector<int> visited(n, 0);

        while (done < n) {
            for (int i = 0; i < n; i++)
                if (!visited[i] && processes[i].arrival <= time) {
                    ready.push(i); visited[i] = 1;
                }
            if (ready.empty()) { addBlock(-1, time, time + 1); time++; continue; }

            int idx = ready.front(); ready.pop();
            Process &p = processes[idx];
            int run = min(q, p.remaining);
            addBlock(p.pid, time, time + run);
            time += run;
            p.remaining -= run;
            // new arrivals join the queue before the current process goes back
            for (int i = 0; i < n; i++)
                if (!visited[i] && processes[i].arrival <= time) {
                    ready.push(i); visited[i] = 1;
                }
            if (p.remaining > 0) ready.push(idx);
            else {
                p.waiting = (time - p.arrival) - p.burst;
                done++;
            }
        }

        displayStats("Round Robin (q = " + to_string(q) + ")");
        displayGantt();
    }

    // lower priority number = higher priority
    void runPriority() {
        reset();
        int time = 0, done = 0, n = processes.size();
        vector<int> finished(n, 0);

        while (done < n) {
            int idx = -1;
            for (int i = 0; i < n; i++) {
                if (finished[i] || processes[i].arrival > time) continue;
                if (idx == -1
                    || processes[i].priority < processes[idx].priority
                    || (processes[i].priority == processes[idx].priority && processes[i].arrival < processes[idx].arrival))
                    idx = i;
            }
            if (idx == -1) { addBlock(-1, time, time + 1); time++; continue; }
            Process &p = processes[idx];
            addBlock(p.pid, time, time + p.burst);
            p.waiting = time - p.arrival;
            time += p.burst;
            finished[idx] = 1; done++;
        }

        displayStats("Priority (Non-Preemptive)");
        displayGantt();
    }
};

// asks for n processes (with priority if needed)
void inputProcesses(CPUScheduler &s, bool withPriority) {
    s.clearProcesses();
    int n = readInt("Enter number of processes: ", 1);
    for (int i = 0; i < n; i++) {
        cout << "P" << i + 1 << ":\n";
        int at = readInt("  Arrival time: ", 0);
        int bt = readInt("  Burst time  : ", 1);
        int prio = 0;
        if (withPriority) prio = readInt("  Priority (lower number = higher priority): ", 0);
        s.addProcess(i + 1, at, bt, prio);
    }
}

int main() {
    cout << "=========================================\n";
    cout << "   CPU Scheduling Simulator\n";
    cout << "=========================================\n";

    CPUScheduler s;
    int choice;

    do {
        cout << "\nSelect Scheduling Algorithm:\n";
        cout << " 1. First Come First Serve (FCFS)\n";
        cout << " 2. Shortest Job First (SJF)\n";
        cout << " 3. Round Robin (RR)\n";
        cout << " 4. Priority Scheduling\n";
        cout << " 5. Exit\n";
        choice = readInt("Choice: ", 1);

        if (choice == 1) {
            inputProcesses(s, false);
            s.runFCFS();
        }
        else if (choice == 2) {
            inputProcesses(s, false);
            s.runSJF();
        }
        else if (choice == 3) {
            inputProcesses(s, false);
            int q = readInt("Enter Time Quantum: ", 1);
            s.runRoundRobin(q);
        }
        else if (choice == 4) {
            inputProcesses(s, true);
            s.runPriority();
        }
        else if (choice != 5) {
            cout << "  Please choose 1 to 5.\n";
        }
    } while (choice != 5);

    cout << "Bye!\n";
    return 0;
}
