#include <stdio.h>

#define MAX 10

int processes[MAX];
int n;
int coordinator;

int nextProcess(int p) {
    int np = p % n + 1;
    while (!processes[np]) {
        np = np % n + 1;
    }
    return np;
}

void startElection(int initiator) {
    int msg[MAX];
    int count = 0;
    int current = initiator;
    int i, j, max;

    printf("\nProcess %d starts a ring election\n", initiator);

    msg[count++] = initiator;
    current = nextProcess(current);

    while (current != initiator) {
        printf("Process %d receives election message\n", current);
        msg[count++] = current;

        printf("Election message contains: ");
        for (j = 0; j < count; j++) printf("%d ", msg[j]);
        printf("\n");

        current = nextProcess(current);
    }

    max = msg[0];
    for (i = 1; i < count; i++) {
        if (msg[i] > max) max = msg[i];
    }

    coordinator = max;

    printf("\nCoordinator message is circulating: Coordinator = %d\n", coordinator);

    current = initiator;
    do {
        printf("Process %d acknowledges new coordinator\n", current);
        current = nextProcess(current);
    } while (current != initiator);

    printf("\nFinal Coordinator: %d\n", coordinator);
}

void displayProcesses() {
    int i;
    printf("\nCurrent process status:\n");
    for (i = 1; i <= n; i++) {
        printf("Process %d: %s\n", i, processes[i] ? "Active" : "Down");
    }
    printf("Current Coordinator: %d\n", coordinator);
}

int main() {
    int choice, pid;
    int i;

    printf("Enter number of processes (<=10): ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) processes[i] = 1;

    coordinator = n;

    while (1) {
        printf("\nMenu:\n");
        printf("1. Crash a process\n");
        printf("2. Recover a process\n");
        printf("3. Start an election\n");
        printf("4. Display status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter process ID to crash: ");
            scanf("%d", &pid);
            if (pid >= 1 && pid <= n) {
                processes[pid] = 0;
                printf("Process %d crashed.\n", pid);
                if (pid == coordinator) printf("Coordinator crashed! Start a new election.\n");
            } else {
                printf("Invalid PID!\n");
            }
            break;

        case 2:
            printf("Enter process ID to recover: ");
            scanf("%d", &pid);
            if (pid >= 1 && pid <= n) {
                processes[pid] = 1;
                printf("Process %d recovered.\n", pid);
                startElection(pid);
            } else {
                printf("Invalid PID!\n");
            }
            break;

        case 3:
            printf("Enter process ID to start election: ");
            scanf("%d", &pid);
            if (pid >= 1 && pid <= n) {
                if (processes[pid]) startElection(pid);
                else printf("Process %d is down. Cannot start election.\n", pid);
            } else {
                printf("Invalid PID!\n");
            }
            break;

        case 4:
            displayProcesses();
            break;

        case 5:
            return 0;

        default:
            printf("Invalid choice!\n");
        }
    }
}