#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int findFutureIndex(const vector<int>& pages, int currentIndex, int value) {
    for (int i = currentIndex + 1; i < pages.size(); i++) {
        if (pages[i] == value)
            return i;
    }
    return INT_MAX;
}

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
            } 
            else {
                int farthestIndex = -1;
                int replacePage = -1;

                for (int p : frame) {
                    int future = findFutureIndex(pages, i, p);
                    if (future > farthestIndex) {
                        farthestIndex = future;
                        replacePage = p;
                    }
                }

                auto rem = find(frame.begin(), frame.end(), replacePage);
                frame.erase(rem);
                frame.push_back(page);
            }
        }
    }

    cout << "Total Page Faults: " << faults << "\n";

    return 0;
}
