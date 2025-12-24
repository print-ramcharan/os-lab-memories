#include <stdio.h>
#include <stdlib.h>

typedef struct Process {
    int pid;
    int arrival;
    int burst;
    int waiting;
    int turnAround;
} PCB;

typedef struct Node {
    PCB *job;
    struct Node *next;
} Node;

static Node *front = NULL, *rear = NULL;

static void enqueue(PCB *p)
{
    Node *n = malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->job  = p;
    n->next = NULL;

    if (!front) front = rear = n;
    else        rear = rear->next = n;
}

static PCB *dequeue(void)
{
    if (!front) return NULL;
    Node *tmp = front;
    PCB  *ret = tmp->job;
    front = front->next;
    if (!front) rear = NULL;
    free(tmp);
    return ret;
}

static int cmpArrival(const void *a, const void *b)
{
    return ((const PCB *)a)->arrival - ((const PCB *)b)->arrival;
}

static void fcfs(PCB p[], int n)
{
    qsort(p, n, sizeof(PCB), cmpArrival);

    int clock = 0;
    int idx   = 0;
    int totalW = 0, totalT = 0;

    while (idx < n || front) {
        while (idx < n && p[idx].arrival <= clock)
            enqueue(&p[idx++]);

        if (!front) { clock = p[idx].arrival; continue; }

        PCB *cur = dequeue();
        cur->waiting    = clock - cur->arrival;
        cur->turnAround = cur->waiting + cur->burst;

        totalW += cur->waiting;
        totalT += cur->turnAround;

        clock  += cur->burst;
    }

    puts("\nPID  Arr  Burst  Wait  Turn");
    for (int i = 0; i < n; i++)
        printf("%3d  %4d  %5d  %4d  %4d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].turnAround);

    printf("\nAverage waiting time   = %.2f ms",
           (double)totalW / n);
    printf("\nAverage turnaround time= %.2f ms\n",
           (double)totalT / n);
}

int main(void)
{
    PCB jobs[] = {
        {1, 0, 5},
        {2, 2, 3},
        {3, 4, 2},
        {4, 6, 8}
    };
    int n = sizeof jobs / sizeof jobs[0];

    fcfs(jobs, n);
    return 0;
}
