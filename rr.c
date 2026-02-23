#include <stdio.h>

int main() {
    int n = 4;
    int quantum = 3;

    int arrival[] = {0, 1, 2, 3};
    int burst[]   = {8, 4, 9, 5};
    int remaining[4];
    int completion[4] = {0};
    int visited[4] = {0};

    // Initialize remaining times
    for (int i = 0; i < n; i++)
        remaining[i] = burst[i];

    // Circular queue for process indices
    int q[100], front = 0, rear = 0;
    int time = 0, completed = 0;

    // Push first process
    q[rear++] = 0;
    visited[0] = 1;

    while (completed < n) {
        if (front == rear) {
            // Queue empty, increment time
            time++;
            for (int i = 0; i < n; i++) {
                if (!visited[i] && arrival[i] <= time) {
                    q[rear++] = i;
                    visited[i] = 1;
                }
            }
            continue;
        }

        int i = q[front++];
        int exec = remaining[i] < quantum ? remaining[i] : quantum;
        remaining[i] -= exec;
        time += exec;

        // Check for newly arrived processes
        for (int j = 0; j < n; j++) {
            if (!visited[j] && arrival[j] <= time) {
                q[rear++] = j;
                visited[j] = 1;
            }
        }

        if (remaining[i] > 0) {
            q[rear++] = i; // re-add to queue
        } else {
            completion[i] = time;
            completed++;
        }
    }

    double totalWT = 0, totalTAT = 0;

    printf("\nRound Robin Scheduling Results:\n");
    printf("Process\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {
        int tat = completion[i] - arrival[i];
        int wt = tat - burst[i];

        totalWT += wt;
        totalTAT += tat;

        printf("P%d\t%d\t%d\t%d\n", i+1, completion[i], tat, wt);
    }

    printf("\nAverage Waiting Time: %.2f", totalWT/n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT/n);

    return 0;
}