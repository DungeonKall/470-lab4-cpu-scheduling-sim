#include "common.h"

/*
  round robin (rr)
  processes are scheduled in a circular queue
  each process gets up to quantum time units
  if it finishes early, it leaves the system
  if not finished, it goes to the back of the queue
*/

typedef struct {
    int *data;
    int front;
    int back;
    int size;
    int cap;
} IntQueue;

//allocate array capacity cap
static void q_init(IntQueue *q, int cap) {
    q->data = (int *)malloc(sizeof(int) * cap);
    q->front = 0;
    q->back = 0;
    q->size = 0;
    q->cap = cap;
}

  //free the allocated array
static void q_free(IntQueue *q) {
    free(q->data);
}

  //push a process int into the queue
static void q_push(IntQueue *q, int x) {
    q->data[q->back] = x;
    q->back = (q->back + 1) % q->cap;
    q->size++;
}

  // pop from the front of the queue
static int q_pop(IntQueue *q) {
    int x = q->data[q->front];
    q->front = (q->front + 1) % q->cap;
    q->size--;
    return x;
}

static int q_empty(IntQueue *q) {
    return q->size == 0;
}

int main(void) {
    int n;
    int quantum;

    printf("enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("invalid n\n");
        return 1;
    }

    printf("enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum <= 0) {
        printf("invalid quantum\n");
        return 1;
    }

    Process *p = (Process *)malloc(sizeof(Process) * n);
    if (!p) {
        printf("malloc failed\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("enter pid arrival burst for process %d: ", i + 1);
        if (scanf("%d %d %d", &p[i].pid, &p[i].arrival, &p[i].burst) != 3) {
            printf("invalid input\n");
            free(p);
            return 1;
        }

        p[i].remaining = p[i].burst;
        p[i].completion = -1;
        p[i].waiting = 0;
        p[i].turnaround = 0;
    }

    sort_by_arrival(p, n);

    // queue stores index into the process array
    IntQueue q;
    q_init(&q, n + 1);

    int time = 0;
    int completed = 0;

    int next_to_arrive = 0; // pointer into sorted by arrival array

    printf("\nexecution order (time -> pid):\n");

    // helper to add all processes that have arrived by current time
    while (next_to_arrive < n && p[next_to_arrive].arrival <= time) {
        q_push(&q, next_to_arrive);
        next_to_arrive++;
    }

    while (completed < n) {
        if (q_empty(&q)) {
            // no ready processes means cpu idle, jump time forward to next arrival
            if (next_to_arrive < n) {
                if (time < p[next_to_arrive].arrival) {
                    printf("t=%d -> idle\n", time);
                    time = p[next_to_arrive].arrival;
                }
                while (next_to_arrive < n && p[next_to_arrive].arrival <= time) {
                    q_push(&q, next_to_arrive);
                    next_to_arrive++;
                }
                continue;
            } else {
                // should not happen if completed < n, but safe guard
                break;
            }
        }

        int idx = q_pop(&q);

        // run this process for up to quantum time units
        printf("t=%d -> p%d\n", time, p[idx].pid);

        int slice = quantum;
        if (p[idx].remaining < slice) {
            slice = p[idx].remaining;
        }

        // advance time by slice
        // during this slice, other processes may arrive, so we add them after time moves
        p[idx].remaining -= slice;
        time += slice;

        // queue any processes that arrived during/at this time
        while (next_to_arrive < n && p[next_to_arrive].arrival <= time) {
            q_push(&q, next_to_arrive);
            next_to_arrive++;
        }

        if (p[idx].remaining == 0) {
            // finished
            p[idx].completion = time;
            completed++;
        } else {
            // not finished, goes to back of queue
            q_push(&q, idx);
        }
    }

    for (int i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    print_results(p, n);

    q_free(&q);
    free(p);
    return 0;
}
