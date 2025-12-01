#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

int main() {
    int n, frames;
    cout << "Enter number of page references: ";
    cin >> n;

    vector<int> pages(n);
    cout << "Enter reference string:\n";
    for (int i = 0; i < n; i++)
        cin >> pages[i];

    cout << "Enter number of frames: ";
    cin >> frames;

    queue<int> q;               // FIFO queue for pages
    unordered_set<int> inFrame; // tracks pages currently in frames
    int faults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        // page not in memory
        if (inFrame.find(page) == inFrame.end()) {
            faults++;

            if ((int)q.size() < frames) {
                q.push(page);
                inFrame.insert(page);
            }
            else {
                int removePage = q.front();
                q.pop();
                inFrame.erase(removePage);

                q.push(page);
                inFrame.insert(page);
            }
        }
    }

    cout << "Total Page Faults: " << faults << "\n";

    return 0;
}
