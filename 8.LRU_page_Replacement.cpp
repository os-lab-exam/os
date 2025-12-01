#include <iostream>
#include <vector>
#include <algorithm>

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

    vector<int> frame;
    int faults = 0;

    for (int i = 0; i < n; i++) {
        int page = pages[i];

        auto it = find(frame.begin(), frame.end(), page);

        if (it == frame.end()) {
            faults++;

            if (frame.size() < (size_t)frames) {
                frame.push_back(page);
            } else {
                frame.erase(frame.begin());
                frame.push_back(page);
            }
        } 
        else {
            frame.erase(it);
            frame.push_back(page);
        }
    }

    cout << "Total Page Faults: " << faults << "\n";

    return 0;
}
