#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct Process {
    int id;
    int at;
    int bt;
    int rem;
    int ft;
};

int main() {
    int n, qt;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Arrival time for P" << i + 1 << ": ";
        cin >> p[i].at;
        cout << "Burst time for P" << i + 1 << ": ";
        cin >> p[i].bt;
        p[i].rem = p[i].bt;
        p[i].ft = 0;
    }

    cout << "Enter time quantum: ";
    cin >> qt;

    queue<int> q;
    vector<bool> added(n, false);

    int time = 0, completed = 0;

    while (completed < n) {

        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].at <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        if (q.empty()) {
            time++;
            continue;
        }

        int idx = q.front();
        q.pop();

        int run = (p[idx].rem > qt) ? qt : p[idx].rem;

        time += run;
        p[idx].rem -= run;

        for (int i = 0; i < n; i++) {
            if (!added[i] && p[i].at <= time) {
                q.push(i);
                added[i] = true;
            }
        }

        if (p[idx].rem > 0) {
            q.push(idx);
        } else {
            p[idx].ft = time;
            completed++;
        }
    }

    cout << "P  AT  BT  FT  TAT  WT\n";
    for (int i = 0; i < n; i++) {
        int tat = p[i].ft - p[i].at;
        int wt = tat - p[i].bt;

        cout << p[i].id << "  " << p[i].at << "  "
             << p[i].bt << "  " << p[i].ft
             << "  " << tat << "  " << wt << "\n";
    }

    return 0;
}
