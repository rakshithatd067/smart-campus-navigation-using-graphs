#include <stdio.h>
#include <stdlib.h>

#define N 17
#define INF 99999
#define WALK_SPEED 80 /* metres per minute */

/* Campus locations */
const char *place[N] = {
    "Main Gate", "Admin Block", "Library", "ISE Block",
    "CSE Block", "Sports Complex", "Auditorium",
    "EC Block", "BCA Block", "Civil Block", "MCA Block",
    "Pharmacy Block", "Hospital", "BSc Nursing", "School",
    "Canteen", "Store"
};

/* Adjacency matrix: graph[u][v] = distance in metres, 0 = no path */
int graph[N][N] = {0};

/* Add a two-way path */
void addPath(int u, int v, int d) {
    graph[u][v] = d;
    graph[v][u] = d;
}

/* Read an integer safely (letters no longer cause an endless loop) */
int readInt(const char *prompt) {
    int value, result, c;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        if (result == EOF)
            exit(0);
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (result == 1)
            return value;
        printf("Please enter a number.\n");
    }
}

void showPlaces(void) {
    printf("\nAvailable Places:\n");
    for (int i = 0; i < N; i++)
        printf("%d. %s\n", i + 1, place[i]);
}

/* Returns a 0-based index, or -1 if invalid */
int readPlace(const char *prompt) {
    int p = readInt(prompt);

    if (p < 1 || p > N) {
        printf("Invalid place!\n");
        return -1;
    }
    return p - 1;
}

/* List every path once */
void showPaths(void) {
    printf("\nCampus Paths:\n");
    for (int u = 0; u < N; u++)
        for (int v = u + 1; v < N; v++)
            if (graph[u][v])
                printf("%-15s <-> %-15s %4d m\n",
                       place[u], place[v], graph[u][v]);
}

/* Depth First Search */
void dfs(int u, int visited[]) {
    visited[u] = 1;
    printf("%s | ", place[u]);

    for (int v = 0; v < N; v++)
        if (graph[u][v] && !visited[v])
            dfs(v, visited);
}

/* Breadth First Search */
void bfs(int start) {
    int visited[N] = {0};
    int queue[N];
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int u = queue[front++];
        printf("%s | ", place[u]);

        for (int v = 0; v < N; v++) {
            if (graph[u][v] && !visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
}

/* Print the route from source to destination */
void printRoute(const int parent[], int dest) {
    int route[N];
    int count = 0;

    while (dest != -1) {
        route[count++] = dest;
        dest = parent[dest];
    }

    printf("Route: ");
    for (int i = count - 1; i >= 0; i--) {
        printf("%s", place[route[i]]);
        if (i > 0)
            printf(" -> ");
    }
}

/* Dijkstra's Shortest Path */
void shortestPath(int src, int dest) {
    int dist[N], parent[N];
    int done[N] = {0};

    for (int i = 0; i < N; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int c = 0; c < N; c++) {
        int u = -1;

        /* Find nearest unfinished place */
        for (int i = 0; i < N; i++)
            if (!done[i] && (u == -1 || dist[i] < dist[u]))
                u = i;

        if (u == -1 || dist[u] == INF)
            break;
        done[u] = 1;

        /* Update neighbouring places */
        for (int v = 0; v < N; v++) {
            if (graph[u][v] && !done[v] &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    if (dist[dest] == INF) {
        printf("No route available.\n");
        return;
    }

    printRoute(parent, dest);
    printf("\nTotal Distance: %d metres\n", dist[dest]);
    printf("Approx. Walking Time: %d minute(s)\n",
           (dist[dest] + WALK_SPEED - 1) / WALK_SPEED);
}

int main(void) {
    int choice, start, src, dest;

    /* Campus paths and distances */
    addPath(0, 1, 50);
    addPath(1, 2, 70);
    addPath(2, 3, 80);
    addPath(3, 4, 100);
    addPath(4, 6, 100);

    /* Alternative paths */
    addPath(0, 2, 150);
    addPath(1, 3, 200);
    addPath(2, 4, 220);
    addPath(4, 5, 150);
    addPath(5, 6, 200);

    /* New blocks and facilities */
    addPath(0, 14, 60);
    addPath(0, 16, 40);
    addPath(1, 15, 60);
    addPath(16, 15, 50);
    addPath(4, 7, 70);
    addPath(3, 8, 90);
    addPath(6, 10, 80);
    addPath(7, 9, 80);
    addPath(10, 9, 90);
    addPath(9, 11, 100);
    addPath(11, 12, 60);
    addPath(12, 13, 50);
    addPath(10, 13, 90);

    printf("================================\n");
    printf(" SMART CAMPUS NAVIGATION SYSTEM\n");
    printf("================================\n");

    do {
        printf("\n1. BFS Traversal");
        printf("\n2. DFS Traversal");
        printf("\n3. Display Places");
        printf("\n4. Display Campus Paths");
        printf("\n5. Find Shortest Route");
        printf("\n0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
        case 1:
        case 2:
            showPlaces();
            start = readPlace("Enter starting place (1-17): ");
            if (start < 0)
                break;

            if (choice == 1) {
                printf("BFS Traversal:\n");
                bfs(start);
            } else {
                int visited[N] = {0};
                printf("DFS Traversal:\n");
                dfs(start, visited);
            }
            printf("\n");
            break;

        case 3:
            showPlaces();
            break;

        case 4:
            showPaths();
            break;

        case 5:
            showPlaces();
            src = readPlace("Enter source (1-17): ");
            if (src < 0)
                break;
            dest = readPlace("Enter destination (1-17): ");
            if (dest < 0)
                break;
            shortestPath(src, dest);
            break;

        case 0:
            printf("\nThank you for using the system!\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
