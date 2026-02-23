#include <stdio.h>
#include <limits.h>

int main() {
    int n = 4;

    int arrival[] = {0, 1, 2, 3};
    int burst[]   = {8, 4, 9, 5};
    int remaining[4];
    int completion[4] = {0};

    for (int i = 0; i < n; i++) {
        remaining[i] = burst[i];
    }

    int completed = 0, time = 0, min_index;
    int min_time;

    while (completed < n) {
        min_time = INT_MAX;
        min_index = -1;

        for (int i = 0; i < n; i++) {
            if (arrival[i] <= time && remaining[i] > 0 && remaining[i] < min_time) {
                min_time = remaining[i];
                min_index = i;
            }
        }

        if (min_index == -1) {
            time++;
            continue;
        }

        remaining[min_index]--;
        time++;

        if (remaining[min_index] == 0) {
            completed++;
            completion[min_index] = time;
        }
    }

    double totalWT = 0, totalTAT = 0;

    printf("\nSRTF Scheduling Results:\n");
    printf("Process\tCT\tTAT\tWT\n");

    for (int i = 0; i < n; i++) {
        int tat = completion[i] - arrival[i];
        int wt = tat - burst[i];

        totalWT += wt;
        totalTAT += tat;

        printf("P%d\t%d\t%d\t%d\n", i + 1, completion[i], tat, wt);
    }

    printf("\nAverage Waiting Time: %.2f", totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);

    return 0;
}