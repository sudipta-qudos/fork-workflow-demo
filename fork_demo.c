#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

/* Attempt to fork as many child processes as possible until the system
   limit (EAGAIN / ENOMEM) is reached.  Every child prints its PID and
   exits immediately; the parent waits for all of them and prints a
   summary. */

int main(void)
{
    int   count  = 0;
    pid_t pid;

    printf("Parent PID: %d\n", (int)getpid());
    fflush(stdout);

    while (1) {
        int seq = count; /* snapshot before fork so child gets a unique number */
        pid = fork();

        if (pid < 0) {
            /* fork() failed - we have hit the system limit */
            if (errno == EAGAIN || errno == ENOMEM) {
                printf("fork() failed after %d child processes "
                       "(system limit reached: %s)\n",
                       count, (errno == EAGAIN) ? "EAGAIN" : "ENOMEM");
            } else {
                perror("fork");
            }
            break;
        }

        if (pid == 0) {
            /* Child: print its sequence number and PID, then exit */
            printf("  child[%d] PID=%d\n", seq, (int)getpid());
            fflush(stdout);
            _exit(0);
        }

        /* Parent: keep a count and try to fork again */
        count++;
    }

    /* Wait for all children to avoid zombies */
    while (wait(NULL) > 0)
        ;

    printf("Total child processes forked: %d\n", count);
    return 0;
}
