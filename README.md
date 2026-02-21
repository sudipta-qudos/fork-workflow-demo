# fork-workflow-demo
 I want to check how does fork work 

## fork_demo.c

A C program that calls `fork()` in a loop to spawn **as many child processes as possible** until the system limit is reached (`EAGAIN` / `ENOMEM`).

### Build

```bash
gcc -o fork_demo fork_demo.c
```

### Run

```bash
./fork_demo
```

Each child prints its sequence number and PID, then exits.  
The parent waits for every child and prints the total count.
