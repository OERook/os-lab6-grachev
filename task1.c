#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <time.h>

void print_info(const char *name) {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm *t = localtime(&tv.tv_sec);
    printf("%s: PID=%d, PPID=%d, время=%02d:%02d:%02d:%03d\n",
           name, getpid(), getppid(),
           t->tm_hour, t->tm_min, t->tm_sec, (int)(tv.tv_usec / 1000));
}

int main(void) {
    if (fork() == 0) {
        print_info("Потомок 1");
        sleep(1);
        return 0;
    }

    if (fork() == 0) {
        print_info("Потомок 2");
        sleep(1);
        return 0;
    }

    print_info("Родитель");
    system("ps -x");

    wait(NULL);
    wait(NULL);
    return 0;
}
