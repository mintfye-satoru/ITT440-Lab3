#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

void sigint_handler(int sig) {
    const char msg[] = "\nInterrupt detected! Program terminated.\n";
    write(STDOUT_FILENO, msg, sizeof(msg) - 1);
    _exit(130);
}

int isPrime(int num) {
    if(num < 2)
        return 0;

    for(int i = 2; i <= num / i; i++) {
        if(num % i == 0)
            return 0;
    }

    return 1;
}

int main(void) {
    int fd[2];
    int number;

    signal(SIGINT, sigint_handler);

    if(pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }

    pid_t pid = fork();

    if(pid == 0) {
        signal(SIGINT, SIG_DFL);
        close(fd[0]);

        printf("Child: Enter a number: ");
        fflush(stdout);

        if(scanf("%d", &number) != 1) {
            printf("Invalid input.\n");
            exit(1);
        }

        write(fd[1], &number, sizeof(number));
        close(fd[1]);

        exit(0);
    }
    else if(pid > 0) {
        close(fd[1]);

        ssize_t bytes = read(fd[0], &number, sizeof(number));
        close(fd[0]);
        wait(NULL);

        if(bytes != sizeof(number))
            return 1;

        if(isPrime(number))
            printf("Parent: %d is a prime number.\n", number);
        else
            printf("Parent: %d is not a prime number.\n", number);
    }
    else {
        perror("fork");
        return 1;
    }

    return 0;
}
