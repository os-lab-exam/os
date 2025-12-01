#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <unistd.h>

using namespace std;

mutex mtx;
mutex writeLock;
int readCount = 0;
int sharedData = 0;

void reader(int id) {
    mtx.lock();
    readCount++;
    if (readCount == 1)
        writeLock.lock();
    mtx.unlock();

    cout << "Reader " << id << " reads: " << sharedData << endl;
    sleep(1);

    mtx.lock();
    readCount--;
    if (readCount == 0)
        writeLock.unlock();
    mtx.unlock();
}

void writer(int id) {
    writeLock.lock();
    sharedData++;
    cout << "Writer " << id << " writes: " << sharedData << endl;
    sleep(1);
    writeLock.unlock();
}

int main() {
    thread readers[3], writers[2];

    for (int i = 0; i < 3; i++)
        readers[i] = thread(reader, i + 1);

    for (int i = 0; i < 2; i++)
        writers[i] = thread(writer, i + 1);

    for (int i = 0; i < 3; i++)
        readers[i].join();

    for (int i = 0; i < 2; i++)
        writers[i].join();

    return 0;
}
