#include <stdio.h>

#define MAX_P 10
#define MAX_R 10


int calculateNeed(int n, int m,
                  int alloc[MAX_P][MAX_R],
                  int max[MAX_P][MAX_R],
                  int need[MAX_P][MAX_R])
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (alloc[i][j] < 0 || max[i][j] < 0)
            {
                printf("\nError: Resource counts cannot be negative.\n");
                return 0;
            }

            if (alloc[i][j] > max[i][j])
            {
                printf("\nError: Allocation[%d][%d] (%d) exceeds Max[%d][%d] (%d).\n",
                       i, j, alloc[i][j], i, j, max[i][j]);
                return 0;
            }

            need[i][j] = max[i][j] - alloc[i][j];
        }
    }

    return 1;
}


void displayMatrix(const char *title, int n, int m,
                   int mat[MAX_P][MAX_R])
{
    printf("\n%s Matrix:\n", title);

    printf("Process\t");

    for (int j = 0; j < m; j++)
    {
        printf("R%d\t", j);
    }

    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("P%d\t", i);

        for (int j = 0; j < m; j++)
        {
            printf("%d\t", mat[i][j]);
        }

        printf("\n");
    }
}

int isSafeState(int n, int m,
                int alloc[MAX_P][MAX_R],
                int need[MAX_P][MAX_R],
                int avail[MAX_R],
                int safeSeq[MAX_P])
{
    int work[MAX_R];
    int finish[MAX_P] = {0};
    int count = 0;

      for (int j = 0; j < m; j++)
    {
        work[j] = avail[j];
    }

    while (count < n)
    {
        int found = 0;
        for (int i = 0; i < n; i++)
        {
            if (finish[i]) continue;
            int canFinish = 1;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { canFinish = 0; break; }
            if (canFinish)
            {
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                safeSeq[count++] = i;
                finish[i] = 1;
                found = 1;
            }
        }
        if (!found) return 0;
    }
    return 1;
}

int main(void)
{
    int n, m;
    int alloc[MAX_P][MAX_R] = {{0}}, max[MAX_P][MAX_R] = {{0}};
    int need[MAX_P][MAX_R] = {{0}}, avail[MAX_R] = {0}, safeSeq[MAX_P] = {0};

    printf("Enter number of processes (1-%d) and resources (1-%d): ", MAX_P, MAX_R);
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > MAX_P || m < 1 || m > MAX_R)
    {
        printf("Error: Invalid process or resource count.\n");
        return 1;
    }

    printf("Enter allocation matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (scanf("%d", &alloc[i][j]) != 1)
            {
                printf("Error: Invalid allocation matrix input.\n");
                return 1;
            }

    printf("Enter maximum demand matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (scanf("%d", &max[i][j]) != 1)
            {
                printf("Error: Invalid maximum demand matrix input.\n");
                return 1;
            }

    printf("Enter available resource vector (%d values):\n", m);
    for (int j = 0; j < m; j++)
        if (scanf("%d", &avail[j]) != 1 || avail[j] < 0)
        {
            printf("Error: Available counts must be non-negative integers.\n");
            return 1;
        }

    if (!calculateNeed(n, m, alloc, max, need)) return 1;
    displayMatrix("Allocation", n, m, alloc);
    displayMatrix("Maximum", n, m, max);
    displayMatrix("Need", n, m, need);

    if (isSafeState(n, m, alloc, need, avail, safeSeq))
    {
        printf("\nSystem is in a safe state.\nSafe sequence: ");
        for (int i = 0; i < n; i++)
            printf("P%d%s", safeSeq[i], i == n - 1 ? "\n" : " -> ");
    }
    else printf("\nSystem is not in a safe state. No safe sequence exists.\n");
    return 0;
}