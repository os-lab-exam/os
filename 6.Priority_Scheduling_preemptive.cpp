#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Process {
    int id;
    int at;
    int bt;
    int rem;
    int pr;
    int ft;
};

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        cout << "Arrival time for P" << i + 1 << ": ";
        cin >> p[i].at;
        cout << "Burst time for P" << i + 1 << ": ";
        cin >> p[i].bt;
        cout << "Priority for P" << i + 1 << ": ";
        cin >> p[i].pr;

        p[i].rem = p[i].bt;
        p[i].ft = 0;
    }

    int completed = 0;
    int time = 0;
    int last = -1;  

    while (completed < n) {
        int idx = -1;
        int best_pr = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rem > 0 && p[i].pr < best_pr) {
                best_pr = p[i].pr;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        p[idx].rem--;
        time++;

        if (p[idx].rem == 0) {
            p[idx].ft = time;
            completed++;
        }
    }

    cout << "P  AT  BT  PR  FT  TAT  WT\n";

    for (int i = 0; i < n; i++) {
        int tat = p[i].ft - p[i].at;
        int wt = tat - p[i].bt;

        cout << p[i].id << "  " << p[i].at << "  "
             << p[i].bt << "  " << p[i].pr << "  "
             << p[i].ft << "  " << tat << "  " << wt << "\n";
    }

    return 0;
}
