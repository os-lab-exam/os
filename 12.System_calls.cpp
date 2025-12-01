#include <iostream>
#include <fcntl.h>      // open
#include <unistd.h>     // read, write, close, fork
#include <sys/wait.h>   // wait
using namespace std;

int main() {

    int fd = open("testfile.txt", O_CREAT | O_RDWR, 0644);
    if (fd < 0) {
        cout << "Error opening file\n";
        return 1;
    }

    const char* msg = "Hello OS Lab\n";
    write(fd, msg, 13);

    lseek(fd, 0, SEEK_SET);

    pid_t pid = fork();

    if (pid < 0) {
        cout << "Fork failed\n";
        return 1;
    }

    if (pid == 0) {

        char buffer[50];
        int n = read(fd, buffer, sizeof(buffer));
        buffer[n] = '\0';

        cout << "Child Process Read: " << buffer;

        close(fd);

    } else {

        wait(NULL);

        cout << "Parent Process: Child finished.\n";

        close(fd);
    }

    return 0;
}
