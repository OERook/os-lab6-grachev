#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

int main(int argc, char *argv[]) {
    if (argc < 3) return 1;

    int gens = atoi(argv[1]);
    int kids = atoi(argv[2]);

    int num = 1;

    for (int g = 0; g < gens; g++) {
        int is_child = 0;
        for (int i = 0; i < kids; i++) {
            if (fork() == 0) {
                num = (num - 1) * kids + i + 2;
                is_child = 1;
                break;
            }
        }
        if (!is_child) break;
    }

    int t_ms = num * 200;

    while (1) {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        struct tm *t = localtime(&tv.tv_sec);
        printf("Процесс #%d | PID=%d | PPID=%d | время=%02d:%02d:%02d:%03d (t=%d мс)\n",
               num, getpid(), getppid(),
               t->tm_hour, t->tm_min, t->tm_sec, (int)(tv.tv_usec / 1000), t_ms);
        usleep(t_ms * 1000);
    }

    return 0;
}
