#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// this struct models one process in the simulation
typedef struct {
    int pid;
    int arrival;
    int burst;

    int remaining;
    int completion;
    int waiting;
    int turnaround;
} Process;


  // simple helper to swap two Process structs
static inline void swap_process(Process *a, Process *b) {
    Process tmp = *a;
    *a = *b;
    *b = tmp;
}


  // sort by arrival time and pid as a tie breaker
static inline void sort_by_arrival(Process *p, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (p[j].arrival > p[j + 1].arrival ||
               (p[j].arrival == p[j + 1].arrival && p[j].pid > p[j + 1].pid)) {
                swap_process(&p[j], &p[j + 1]);
            }
        }
    }
}


  // prints the required table for the lab
  // pid, arrival, burst, waiting, turnaround

static inline void print_results(Process *p, int n) {
    double sum_wait = 0.0;
    double sum_turn = 0.0;

    printf("\nprocess results:\n");
    printf("pid\tarrival\tburst\twaiting\tturnaround\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].waiting, p[i].turnaround);
        sum_wait += p[i].waiting;
        sum_turn += p[i].turnaround;
    }

    printf("------------------------------------------------\n");
    printf("avg waiting time: %.2f\n", sum_wait / n);
    printf("avg turnaround time: %.2f\n", sum_turn / n);
}

#endif
