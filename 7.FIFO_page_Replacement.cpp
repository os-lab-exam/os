#include <iostream>
#include <vector>
#include <queue>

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

    queue<int> q;
    vector<bool> inFrame(1000, false); 
    int faults = 0;

    for (int i = 0; i < n; i++) {

        int page = pages[i];

        if (!inFrame[page]) {
            faults++;

            if (q.size() < frames) {
                q.push(page);
                inFrame[page] = true;
            } 
            else {
                int removePage = q.front();
                q.pop();
                inFrame[removePage] = false;

                q.push(page);
                inFrame[page] = true;
            }
        }
    }

    cout << "Total Page Faults: " << faults << "\n";

    return 0;
}
