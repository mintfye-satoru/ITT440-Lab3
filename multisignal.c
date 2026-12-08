#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void signal_handler(int sig)
{
    if (sig == SIGINT)
        write(1, "This is a special signal handler for SIGINT\n", 43);

    else if (sig == SIGTSTP)
        write(1, "This is a special signal handler for SIGTSTP\n", 44);

    else if (sig == SIGQUIT)
        write(1, "This is a special signal handler for SIGQUIT\n", 44);
}

int main(void)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    signal(SIGQUIT, signal_handler);

    printf("Enter a string:\n");

    char s[200];
    fgets(s, 200, stdin);

    return 0;
}
