#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 500
#define SIZE 200

struct Log {
    char ip[40];
    char date[50];
    char page[100];
    int status;
    int hour;
};

struct Log logs[MAX];

int count = 0;

void readLogs() {
    FILE *fp = fopen("server.log", "r");

    if (fp == NULL) {
        printf("Error: server.log not found!\n");
        return;
    }

    char line[SIZE];

    while (fgets(line, sizeof(line), fp) && count < MAX) {
        char *token;

        token = strtok(line, " ");
        if (token == NULL) continue;
        strcpy(logs[count].ip, token);

        token = strtok(NULL, " ");
        if (token == NULL) continue;
        strcpy(logs[count].date, token);

        token = strtok(NULL, " ");
        if (token == NULL) continue;
        logs[count].hour = atoi(token);

        token = strtok(NULL, " ");
        if (token == NULL) continue;
        strcpy(logs[count].page, token);

        token = strtok(NULL, " ");
        if (token == NULL) continue;
        logs[count].status = atoi(token);

        count++;
    }

    fclose(fp);
    printf("\n%d log records loaded successfully!\n", count);
}

void statusCount() {
    int codes[10] = {0};
    int values[10] = {200, 301, 302, 400, 401,
                      403, 404, 500, 502, 503};

    printf("\n--- STATUS CODE REPORT ---\n");

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < 10; j++) {
            if (logs[i].status == values[j])
                codes[j]++;
        }
    }

    for (int j = 0; j < 10; j++) {
        if (codes[j] > 0)
            printf("%d : %d requests\n", values[j], codes[j]);
    }
}

void filterStatus() {
    int status;

    printf("\nEnter status code: ");
    scanf("%d", &status);

    printf("\n--- FILTERED LOGS ---\n");

    for (int i = 0; i < count; i++) {
        if (logs[i].status == status) {
            printf("%s %s %s %d\n",
                   logs[i].ip, logs[i].date,
                   logs[i].page, logs[i].status);
        }
    }
}

void topIPs() {
    int used[MAX] = {0};

    printf("\n--- TOP IP ADDRESSES ---\n");

    for (int k = 0; k < 10 && k < count; k++) {
        int max = 0, index = -1;

        for (int i = 0; i < count; i++) {
            if (used[i]) continue;

            int total = 0;

            for (int j = 0; j < count; j++) {
                if (strcmp(logs[i].ip, logs[j].ip) == 0)
                    total++;
            }

            if (total > max) {
                max = total;
                index = i;
            }
        }

        if (index == -1) break;

        printf("%s : %d requests\n", logs[index].ip, max);

        for (int i = 0; i < count; i++) {
            if (strcmp(logs[index].ip, logs[i].ip) == 0)
                used[i] = 1;
        }
    }
}

void topPages() {
    int used[MAX] = {0};

    printf("\n--- TOP REQUESTED PAGES ---\n");

    for (int k = 0; k < 10 && k < count; k++) {
        int max = 0, index = -1;

        for (int i = 0; i < count; i++) {
            if (used[i]) continue;

            int total = 0;

            for (int j = 0; j < count; j++) {
                if (strcmp(logs[i].page, logs[j].page) == 0)
                    total++;
            }

            if (total > max) {
                max = total;
                index = i;
            }
        }

        if (index == -1) break;

        printf("%s : %d requests\n", logs[index].page, max);

        for (int i = 0; i < count; i++) {
            if (strcmp(logs[index].page, logs[i].page) == 0)
                used[i] = 1;
        }
    }
}

void busiestHour() {
    int hours[24] = {0};

    for (int i = 0; i < count; i++) {
        if (logs[i].hour >= 0 && logs[i].hour < 24)
            hours[logs[i].hour]++;
    }

    int max = 0, hour = 0;

    for (int i = 0; i < 24; i++) {
        if (hours[i] > max) {
            max = hours[i];
            hour = i;
        }
    }

    printf("\nBusiest Hour: %02d:00\n", hour);
    printf("Total Requests: %d\n", max);
}

void generateReport() {
    FILE *fp = fopen("report.txt", "w");

    if (fp == NULL) {
        printf("Unable to create report!\n");
        return;
    }

    fprintf(fp, "SERVER LOG ANALYSER REPORT\n");
    fprintf(fp, "=========================\n");
    fprintf(fp, "Total Requests: %d\n\n", count);

    for (int i = 0; i < count; i++) {
        fprintf(fp, "IP: %s | Date: %s | Page: %s | Status: %d\n",
                logs[i].ip, logs[i].date,
                logs[i].page, logs[i].status);
    }

    fclose(fp);
    printf("\nReport saved to report.txt successfully!\n");
}

int main() {
    int choice;

    readLogs();

    do {
        printf("\n========== SERVER LOG ANALYSER ==========\n");
        printf("1. Count Status Codes\n");
        printf("2. Top 10 IP Addresses\n");
        printf("3. Top 10 Requested Pages\n");
        printf("4. Filter by Status Code\n");
        printf("5. Find Busiest Hour\n");
        printf("6. Generate Report\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: statusCount(); break;
            case 2: topIPs(); break;
            case 3: topPages(); break;
            case 4: filterStatus(); break;
            case 5: busiestHour(); break;
            case 6: generateReport(); break;
            case 7: printf("Thank you!\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 7);

    return 0;
}