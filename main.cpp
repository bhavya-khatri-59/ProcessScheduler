#include <bits/stdc++.h>
using namespace std;

struct Process {
    int pid, bt, at, prio;
};

void printResults(const vector<int>& wt, const vector<int>& tat, const vector<Process>& p) {
    int n = p.size();
    float avgWT = 0, avgTAT = 0;
    cout << "\nPID\tAT\tBT\tWT\tTAT\n";
    for (int i = 0; i < n; i++) {
        cout << p[i].pid << "\t" << p[i].at << "\t" << p[i].bt
             << "\t" << wt[i] << "\t" << tat[i] << "\n";
        avgWT += wt[i];
        avgTAT += tat[i];
    }
    cout << "\nAverage Waiting Time: " << avgWT / n;
    cout << "\nAverage Turnaround Time: " << avgTAT / n << "\n";
}

void fcfs(vector<Process> p) {
    int n = p.size();
    sort(p.begin(), p.end(), [](auto &a, auto &b){ return a.at < b.at; });
    vector<int> wt(n), tat(n);
    int t = 0;
    for (int i = 0; i < n; i++) {
        if (t < p[i].at) t = p[i].at;
        wt[i] = t - p[i].at;
        t += p[i].bt;
        tat[i] = wt[i] + p[i].bt;
    }
    cout << "\n--- FCFS Scheduling ---\n";
    printResults(wt, tat, p);
}

void sjf(vector<Process> p) {
    int n = p.size();
    vector<int> wt(n), tat(n);
    vector<bool> done(n, false);
    int t = 0, completed = 0;
    while (completed < n) {
        int idx = -1, mn = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= t && p[i].bt < mn) {
                mn = p[i].bt; idx = i;
            }
        }
        if (idx == -1) { t++; continue; }
        wt[idx] = t - p[idx].at;
        t += p[idx].bt;
        tat[idx] = wt[idx] + p[idx].bt;
        done[idx] = true;
        completed++;
    }
    cout << "\n--- SJF Scheduling ---\n";
    printResults(wt, tat, p);
}

void roundRobin(vector<Process> p, int q) {
    int n = p.size();
    vector<int> remBT(n), wt(n), tat(n);
    for (int i = 0; i < n; i++) remBT[i] = p[i].bt;
    int t = 0;
    queue<int> qReady;
    vector<bool> inQ(n, false);
    int completed = 0;
    while (completed < n) {
        for (int i = 0; i < n; i++)
            if (p[i].at <= t && !inQ[i] && remBT[i] > 0) {
                qReady.push(i);
                inQ[i] = true;
            }
        if (qReady.empty()) { t++; continue; }
        int i = qReady.front(); qReady.pop();
        int run = min(q, remBT[i]);
        remBT[i] -= run;
        t += run;
        for (int j = 0; j < n; j++)
            if (p[j].at <= t && !inQ[j] && remBT[j] > 0) {
                qReady.push(j);
                inQ[j] = true;
            }
        if (remBT[i] > 0) {
            qReady.push(i);
        } else {
            tat[i] = t - p[i].at;
            wt[i] = tat[i] - p[i].bt;
            completed++;
        }
    }
    cout << "\n--- Round Robin Scheduling (q=" << q << ") ---\n";
    printResults(wt, tat, p);
}

void prioritySched(vector<Process> p) {
    int n = p.size();
    vector<int> wt(n), tat(n);
    vector<bool> done(n, false);
    int t = 0, completed = 0;
    while (completed < n) {
        int idx = -1, bestPrio = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= t && p[i].prio < bestPrio) {
                bestPrio = p[i].prio; idx = i;
            }
        }
        if (idx == -1) { t++; continue; }
        wt[idx] = t - p[idx].at;
        t += p[idx].bt;
        tat[idx] = wt[idx] + p[idx].bt;
        done[idx] = true;
        completed++;
    }
    cout << "\n--- Priority Scheduling ---\n";
    printResults(wt, tat, p);
}

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        cout << "PID, Arrival Time, Burst Time, Priority: ";
        cin >> p[i].pid >> p[i].at >> p[i].bt >> p[i].prio;
    }
    while (true) {
        cout << "\nCPU Scheduling Simulator\n";
        cout << "1. FCFS\n2. SJF\n3. Round Robin\n4. Priority\n5. Exit\nChoice: ";
        int ch; cin >> ch;
        if (ch == 1) fcfs(p);
        else if (ch == 2) sjf(p);
        else if (ch == 3) {
            int q; cout << "Enter quantum: "; cin >> q;
            roundRobin(p, q);
        }
        else if (ch == 4) prioritySched(p);
        else break;
    }
    return 0;
}

