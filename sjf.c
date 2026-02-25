#include "common.h"


 // preemptive sjf or srtf (shortest remaining time first)

int main(void) {
    int n;

    printf("enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("invalid n\n");
        return 1;
    }

    Process *p = (Process *)malloc(sizeof(Process) * n);
    if (!p) {
        printf("malloc failed\n");
        return 1;
    }

    // read input processes
    // format is pid arrival burst
    for (int i = 0; i < n; i++) {
        printf("enter pid arrival burst for process %d: ", i + 1);
        if (scanf("%d %d %d", &p[i].pid, &p[i].arrival, &p[i].burst) != 3) {
            printf("invalid input\n");
            free(p);
            return 1;
        }

        // initialize simulation fields
        p[i].remaining = p[i].burst;
        p[i].completion = -1;
        p[i].waiting = 0;
        p[i].turnaround = 0;
    }

    // sorting by arrival makes the simulation easier to reason about
    sort_by_arrival(p, n);

    int time = 0;          // current time in the simulation
    int completed = 0;     // how many processes have finished

    int last_pid = -1;     // for printing execution order without spamming repeats
    printf("\nexecution order (time -> pid):\n");

    // run until all processes complete
    while (completed < n) {
        int best = -1;  // index of best process to run this time unit

        // select the arrived process with the smallest remaining time
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0) {
                if (best == -1 || p[i].remaining < p[best].remaining) {
                    best = i;
                } else if (best != -1 && p[i].remaining == p[best].remaining) {
                    // tie breaker is earlier arrival, then smaller pid
                    if (p[i].arrival < p[best].arrival ||
                       (p[i].arrival == p[best].arrival && p[i].pid < p[best].pid)) {
                        best = i;
                    }
                }
            }
        }

        if (best == -1) {
            // no process has arrived yet or all arrived are finished
            // cpu is idle for this time unit
            if (last_pid != 0) {
                printf("t=%d -> idle\n", time);
                last_pid = 0;
            }
            time++;
            continue;
        }

        // print when the running process changes
        if (p[best].pid != last_pid) {
            printf("t=%d -> p%d\n", time, p[best].pid);
            last_pid = p[best].pid;
        }

        // run selected process for 1 time unit
        p[best].remaining--;
        time++;

        // if it finished, record completion time
        if (p[best].remaining == 0) {
            p[best].completion = time;
            completed++;
        }
    }

    // compute waiting and turnaround for each process
    // turnaround = completion - arrival
    // waiting = turnaround - burst
    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    print_results(p, n);

    free(p);
    return 0;
}
