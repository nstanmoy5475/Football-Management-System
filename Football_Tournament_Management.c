
/*
 * ================================================================
 *   FOOTBALL TOURNAMENT MANAGEMENT + ANALYTICS SYSTEM
 *   Language  : C (Standard C99)
 *   Type      : Console-Based Menu-Driven Program
 *   Algorithms: Merge Sort, Quick Sort, BFS, DFS, Dijkstra
 * ================================================================
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* ================================================================
   CONSTANTS
   ================================================================ */
#define MAX_TEAMS     10
#define MAX_NAME      50
#define MAX_STADIUMS  6
#define INF           99999

/* ================================================================
   STRUCT: Team
   Stores all details about a football team
   ================================================================ */
typedef struct {
    char name[MAX_NAME];
    int  played;
    int  win;
    int  draw;
    int  loss;
    int  goals_for;
    int  goals_against;
    int  points;
} Team;

/* ================================================================
   GLOBAL VARIABLES
   ================================================================ */
Team teams[MAX_TEAMS];   /* Array to store all teams              */
int  team_count = 0;     /* Current number of teams               */

/* Stadium names for Dijkstra */
char stadiums[MAX_STADIUMS][MAX_NAME] = {
    "Emirates Stadium",
    "Anfield",
    "Etihad Stadium",
    "Stamford Bridge",
    "Old Trafford",
    "Villa Park"
};

/* Adjacency matrix for stadium distances (km) */
/* INF means no direct route between stadiums  */
int dist_matrix[MAX_STADIUMS][MAX_STADIUMS] = {
    /*  0      1      2      3      4      5   */
    {   0,   330,   320,    10,   325,   180 }, /* Emirates  */
    { 330,     0,    55,   340,    55,   195 }, /* Anfield   */
    { 320,    55,     0,   325,    45,   140 }, /* Etihad    */
    {  10,   340,   325,     0,   335,   190 }, /* Stamford  */
    { 325,    55,    45,   335,     0,   145 }, /* Old Traff */
    { 180,   195,   140,   190,   145,     0 }  /* Villa Park*/
};

/* ================================================================
   FUNCTION PROTOTYPES
   ================================================================ */
void  display_menu();
void  add_team();
void  show_teams();
void  enter_match_result();
void  show_points_table();
void  generate_fixtures();
void  search_team();

/* Sorting Algorithms */
void  merge_sort(Team arr[], int left, int right);
void  merge(Team arr[], int left, int mid, int right);
void  quick_sort_goals(Team arr[], int low, int high);
int   partition(Team arr[], int low, int high);

/* Graph Algorithms */
void  bfs_knockout(int n);
void  dfs_opponents(int graph[][MAX_TEAMS], int visited[], int node, int n);
void  dijkstra(int src);

/* Utility */
void  print_line(char ch, int len);
void  load_sample_data();
int   find_team(char name[]);

/* ================================================================
   MAIN FUNCTION
   ================================================================ */
int main() {
    int choice;

    printf("\n");
    print_line('=', 60);
    printf("   FOOTBALL TOURNAMENT MANAGEMENT + ANALYTICS SYSTEM\n");
    print_line('=', 60);
    printf("   Loading sample data...\n");
    load_sample_data();
    printf("   Sample data loaded! (%d teams)\n", team_count);
    print_line('=', 60);

    /* Main menu loop */
    do {
        display_menu();
        printf("   Enter your choice: ");
        scanf("%d", &choice);
        getchar(); /* clear newline from buffer */

        switch (choice) {
            case 1:  add_team();           break;
            case 2:  show_teams();         break;
            case 3:  enter_match_result(); break;
            case 4:  show_points_table();  break;
            case 5:  generate_fixtures();  break;
            case 6:  search_team();        break;
            case 7:
                print_line('=', 60);
                printf("   Thank you! Goodbye.\n");
                print_line('=', 60);
                break;
            default:
                printf("   [!] Invalid choice. Try again.\n");
        }

    } while (choice != 7);

    return 0;
}

/* ================================================================
   DISPLAY MENU
   ================================================================ */
void display_menu() {
    printf("\n");
    print_line('-', 60);
    printf("   MAIN MENU\n");
    print_line('-', 60);
    printf("   1. Add Team\n");
    printf("   2. Show All Teams\n");
    printf("   3. Enter Match Result\n");
    printf("   4. Show Points Table  [Merge Sort]\n");
    printf("   5. Generate Fixtures  [BFS + DFS + Dijkstra]\n");
    printf("   6. Search Team        [Quick Sort + Search]\n");
    printf("   7. Exit\n");
    print_line('-', 60);
}

/* ================================================================
   FEATURE 1: ADD TEAM
   ================================================================ */
void add_team() {
    print_line('-', 60);
    printf("   ADD NEW TEAM\n");
    print_line('-', 60);

    if (team_count >= MAX_TEAMS) {
        printf("   [!] Maximum team limit (%d) reached!\n", MAX_TEAMS);
        return;
    }

    Team t;
    printf("   Enter Team Name: ");
    fgets(t.name, MAX_NAME, stdin);
    /* Remove trailing newline */
    t.name[strcspn(t.name, "\n")] = '\0';

    /* Check for duplicate */
    if (find_team(t.name) != -1) {
        printf("   [!] Team '%s' already exists!\n", t.name);
        return;
    }

    /* Initialize all stats to zero */
    t.played = t.win = t.draw = t.loss = 0;
    t.goals_for = t.goals_against = t.points = 0;

    teams[team_count++] = t;
    printf("   [✓] Team '%s' added successfully!\n", t.name);
}

/* ================================================================
   FEATURE 2: SHOW TEAMS
   ================================================================ */
void show_teams() {
    print_line('-', 60);
    printf("   ALL REGISTERED TEAMS\n");
    print_line('-', 60);

    if (team_count == 0) {
        printf("   No teams registered yet.\n");
        return;
    }

    printf("   %-4s %-25s %4s %4s %4s %4s %3s %3s %4s\n",
           "No.", "Team Name", "P", "W", "D", "L", "GF", "GA", "Pts");
    print_line('-', 60);

    for (int i = 0; i < team_count; i++) {
        printf("   %-4d %-25s %4d %4d %4d %4d %3d %3d %4d\n",
               i + 1,
               teams[i].name,
               teams[i].played,
               teams[i].win,
               teams[i].draw,
               teams[i].loss,
               teams[i].goals_for,
               teams[i].goals_against,
               teams[i].points);
    }
    print_line('-', 60);
}

/* ================================================================
   FEATURE 3: ENTER MATCH RESULT
   ================================================================ */
void enter_match_result() {
    print_line('-', 60);
    printf("   ENTER MATCH RESULT\n");
    print_line('-', 60);

    if (team_count < 2) {
        printf("   [!] Need at least 2 teams to enter a result.\n");
        return;
    }

    char home_name[MAX_NAME], away_name[MAX_NAME];
    int  home_goals, away_goals;

    printf("   Enter Home Team Name: ");
    fgets(home_name, MAX_NAME, stdin);
    home_name[strcspn(home_name, "\n")] = '\0';

    printf("   Enter Away Team Name: ");
    fgets(away_name, MAX_NAME, stdin);
    away_name[strcspn(away_name, "\n")] = '\0';

    int hi = find_team(home_name);
    int ai = find_team(away_name);

    if (hi == -1) { printf("   [!] Team '%s' not found!\n", home_name); return; }
    if (ai == -1) { printf("   [!] Team '%s' not found!\n", away_name); return; }
    if (hi == ai) { printf("   [!] Teams must be different!\n"); return; }

    printf("   Enter Home Goals: ");
    scanf("%d", &home_goals);
    printf("   Enter Away Goals: ");
    scanf("%d", &away_goals);
    getchar();

    if (home_goals < 0 || away_goals < 0) {
        printf("   [!] Goals cannot be negative!\n");
        return;
    }

    /* Update stats */
    teams[hi].played++;
    teams[ai].played++;
    teams[hi].goals_for      += home_goals;
    teams[hi].goals_against  += away_goals;
    teams[ai].goals_for      += away_goals;
    teams[ai].goals_against  += home_goals;

    if (home_goals > away_goals) {
        /* Home win */
        teams[hi].win++;   teams[hi].points += 3;
        teams[ai].loss++;
        printf("   [✓] Result: %s WIN!\n", teams[hi].name);
    } else if (home_goals < away_goals) {
        /* Away win */
        teams[ai].win++;   teams[ai].points += 3;
        teams[hi].loss++;
        printf("   [✓] Result: %s WIN!\n", teams[ai].name);
    } else {
        /* Draw */
        teams[hi].draw++;  teams[hi].points += 1;
        teams[ai].draw++;  teams[ai].points += 1;
        printf("   [✓] Result: DRAW!\n");
    }

    printf("   Score: %s %d - %d %s\n",
           teams[hi].name, home_goals, away_goals, teams[ai].name);
}

/* ================================================================
   FEATURE 4: SHOW POINTS TABLE
   Uses MERGE SORT to sort by points (descending)
   ================================================================ */
void show_points_table() {
    print_line('-', 60);
    printf("   POINTS TABLE  [Sorted using Merge Sort]\n");
    print_line('-', 60);

    if (team_count == 0) {
        printf("   No teams available.\n");
        return;
    }

    /* Copy teams array for sorting (don't modify original) */
    Team sorted[MAX_TEAMS];
    for (int i = 0; i < team_count; i++) sorted[i] = teams[i];

    /* Apply Merge Sort */
    merge_sort(sorted, 0, team_count - 1);

    printf("   %-4s %-22s %3s %3s %3s %3s %3s %3s %3s %4s\n",
           "Pos", "Team", "P", "W", "D", "L", "GF", "GA", "GD", "Pts");
    print_line('-', 60);

    for (int i = 0; i < team_count; i++) {
        int gd = sorted[i].goals_for - sorted[i].goals_against;
        printf("   %-4d %-22s %3d %3d %3d %3d %3d %3d %+3d %4d\n",
               i + 1,
               sorted[i].name,
               sorted[i].played,
               sorted[i].win,
               sorted[i].draw,
               sorted[i].loss,
               sorted[i].goals_for,
               sorted[i].goals_against,
               gd,
               sorted[i].points);
    }
    print_line('-', 60);
    printf("   P=Played  W=Win  D=Draw  L=Loss\n");
    printf("   GF=Goals For  GA=Goals Against  GD=Goal Diff\n");
}

/* ================================================================
   FEATURE 5: GENERATE FIXTURES
   Uses BFS (knockout traversal), DFS (opponent graph),
   and Dijkstra (stadium shortest route)
   ================================================================ */
void generate_fixtures() {
    print_line('-', 60);
    printf("   GENERATE FIXTURES & ANALYTICS\n");
    print_line('-', 60);

    if (team_count < 2) {
        printf("   [!] Need at least 2 teams.\n");
        return;
    }

    /* ── All fixtures (Round Robin) ── */
    printf("\n   [A] ROUND ROBIN FIXTURES:\n");
    print_line('-', 40);
    int match = 1;
    for (int i = 0; i < team_count; i++) {
        for (int j = i + 1; j < team_count; j++) {
            printf("   Match %2d: %-20s vs %s\n",
                   match++, teams[i].name, teams[j].name);
        }
    }

    /* ── BFS Knockout Traversal ── */
    printf("\n   [B] KNOCKOUT BRACKET [BFS Traversal]:\n");
    print_line('-', 40);
    bfs_knockout(team_count);

    /* ── DFS Opponent Graph ── */
    printf("\n   [C] OPPONENT CONNECTIONS [DFS Traversal]:\n");
    print_line('-', 40);

    /* Build adjacency matrix for opponents */
    int graph[MAX_TEAMS][MAX_TEAMS];
    memset(graph, 0, sizeof(graph));
    for (int i = 0; i < team_count; i++)
        for (int j = 0; j < team_count; j++)
            if (i != j) graph[i][j] = 1; /* All teams play each other */

    int visited[MAX_TEAMS];
    memset(visited, 0, sizeof(visited));
    printf("   DFS from '%s': ", teams[0].name);
    dfs_opponents(graph, visited, 0, team_count);
    printf("\n");

    /* ── Dijkstra Stadium Routes ── */
    printf("\n   [D] SHORTEST STADIUM ROUTES [Dijkstra]:\n");
    print_line('-', 40);
    dijkstra(0); /* From Emirates Stadium */
}

/* ================================================================
   FEATURE 6: SEARCH TEAM
   Uses Quick Sort (by goals) then linear search
   ================================================================ */
void search_team() {
    print_line('-', 60);
    printf("   SEARCH TEAM  [Quick Sort by Goals + Search]\n");
    print_line('-', 60);

    if (team_count == 0) {
        printf("   No teams available.\n");
        return;
    }

    char search_name[MAX_NAME];
    printf("   Enter Team Name to Search: ");
    fgets(search_name, MAX_NAME, stdin);
    search_name[strcspn(search_name, "\n")] = '\0';

    /* Quick Sort by goals scored first */
    Team sorted[MAX_TEAMS];
    for (int i = 0; i < team_count; i++) sorted[i] = teams[i];
    quick_sort_goals(sorted, 0, team_count - 1);

    printf("\n   Teams sorted by Goals Scored (Quick Sort):\n");
    print_line('-', 40);
    for (int i = 0; i < team_count; i++) {
        printf("   %d. %-25s Goals: %d\n",
               i + 1, sorted[i].name, sorted[i].goals_for);
    }

    /* Now search */
    int idx = find_team(search_name);
    printf("\n");
    print_line('-', 40);

    if (idx == -1) {
        printf("   [!] Team '%s' NOT FOUND.\n", search_name);
    } else {
        printf("   [✓] TEAM FOUND!\n");
        print_line('-', 40);
        printf("   Name          : %s\n",  teams[idx].name);
        printf("   Matches Played: %d\n",  teams[idx].played);
        printf("   Wins          : %d\n",  teams[idx].win);
        printf("   Draws         : %d\n",  teams[idx].draw);
        printf("   Losses        : %d\n",  teams[idx].loss);
        printf("   Goals For     : %d\n",  teams[idx].goals_for);
        printf("   Goals Against : %d\n",  teams[idx].goals_against);
        printf("   Goal Diff     : %d\n",  teams[idx].goals_for - teams[idx].goals_against);
        printf("   Points        : %d\n",  teams[idx].points);
        print_line('-', 40);
    }
}

/* ================================================================
   ALGORITHM 1: MERGE SORT
   Sorts teams by points (descending)
   Time Complexity: O(n log n)
   ================================================================ */
void merge_sort(Team arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        merge_sort(arr, left, mid);       /* Sort left half  */
        merge_sort(arr, mid + 1, right);  /* Sort right half */
        merge(arr, left, mid, right);     /* Merge both      */
    }
}

void merge(Team arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    /* Temporary arrays */
    Team L[MAX_TEAMS], R[MAX_TEAMS];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    /* Merge by points descending; if equal, by goal difference */
    while (i < n1 && j < n2) {
        int gd_l = L[i].goals_for - L[i].goals_against;
        int gd_r = R[j].goals_for - R[j].goals_against;

        if (L[i].points > R[j].points ||
           (L[i].points == R[j].points && gd_l >= gd_r)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

/* ================================================================
   ALGORITHM 2: QUICK SORT
   Sorts teams by goals scored (descending)
   Time Complexity: O(n log n) average, O(n^2) worst
   ================================================================ */
void quick_sort_goals(Team arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quick_sort_goals(arr, low, pi - 1);
        quick_sort_goals(arr, pi + 1, high);
    }
}

int partition(Team arr[], int low, int high) {
    int pivot = arr[high].goals_for; /* Pivot = last element's goals */
    int i = low - 1;

    for (int j = low; j < high; j++) {
        /* Descending order: larger goals come first */
        if (arr[j].goals_for >= pivot) {
            i++;
            Team temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    Team temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

/* ================================================================
   ALGORITHM 3: BFS (Breadth First Search)
   Simulates knockout tournament bracket traversal
   Queue-based level-by-level traversal
   Time Complexity: O(V + E)
   ================================================================ */
void bfs_knockout(int n) {
    if (n < 2) {
        printf("   Need at least 2 teams for knockout.\n");
        return;
    }

    /* Queue using array */
    int queue[MAX_TEAMS * 2];
    int front = 0, rear = 0;

    /* Add all team indices to queue */
    for (int i = 0; i < n; i++) queue[rear++] = i;

    int round = 1;

    /* BFS: process pairs level by level */
    while (rear - front >= 2) {
        printf("   Round %d:\n", round++);
        int next_rear = rear;

        while (front + 1 < next_rear) {
            int t1 = queue[front++];
            int t2 = queue[front++];
            printf("     %-22s  vs  %s\n", teams[t1].name, teams[t2].name);
            /* Winner (simulated: team with more points advances) */
            int winner = (teams[t1].points >= teams[t2].points) ? t1 : t2;
            queue[rear++] = winner;
        }
        /* Odd team gets a bye */
        if (front < next_rear) {
            printf("     %-22s  [BYE - advances automatically]\n", teams[queue[front]].name);
            queue[rear++] = queue[front++];
        }
    }

    if (rear - front == 1) {
        printf("\n   *** TOURNAMENT WINNER: %s ***\n", teams[queue[front]].name);
    }
}

/* ================================================================
   ALGORITHM 4: DFS (Depth First Search)
   Traverses opponent connection graph recursively
   Time Complexity: O(V + E)
   ================================================================ */
void dfs_opponents(int graph[][MAX_TEAMS], int visited[], int node, int n) {
    visited[node] = 1;
    printf("%s ", teams[node].name);

    for (int i = 0; i < n; i++) {
        if (graph[node][i] == 1 && !visited[i]) {
            dfs_opponents(graph, visited, i, n);
        }
    }
}

/* ================================================================
   ALGORITHM 5: DIJKSTRA'S ALGORITHM
   Finds shortest route between stadiums
   Uses adjacency matrix with distance in km
   Time Complexity: O(V^2)
   ================================================================ */
void dijkstra(int src) {
    int dist[MAX_STADIUMS];     /* Shortest distance from src */
    int visited[MAX_STADIUMS];  /* Visited flag               */
    int prev[MAX_STADIUMS];     /* Previous node in path      */

    /* Initialize */
    for (int i = 0; i < MAX_STADIUMS; i++) {
        dist[i]    = INF;
        visited[i] = 0;
        prev[i]    = -1;
    }
    dist[src] = 0;

    /* Dijkstra main loop */
    for (int count = 0; count < MAX_STADIUMS - 1; count++) {
        /* Find unvisited node with minimum distance */
        int u = -1;
        for (int v = 0; v < MAX_STADIUMS; v++) {
            if (!visited[v] && (u == -1 || dist[v] < dist[u]))
                u = v;
        }

        if (dist[u] == INF) break;
        visited[u] = 1;

        /* Relax neighbors */
        for (int v = 0; v < MAX_STADIUMS; v++) {
            if (!visited[v] && dist_matrix[u][v] != INF &&
                dist[u] + dist_matrix[u][v] < dist[v]) {
                dist[v] = dist[u] + dist_matrix[u][v];
                prev[v] = u;
            }
        }
    }

    /* Print results */
    printf("   Shortest routes FROM: %s\n\n", stadiums[src]);
    printf("   %-25s  %8s  %s\n", "Destination", "Dist(km)", "Route");
    print_line('-', 55);

    for (int i = 0; i < MAX_STADIUMS; i++) {
        if (i == src) continue;

        printf("   %-25s  %8d  ", stadiums[i],
               dist[i] == INF ? -1 : dist[i]);

        /* Print path by backtracking through prev[] */
        if (dist[i] == INF) {
            printf("No route");
        } else {
            /* Build path array */
            int path[MAX_STADIUMS], path_len = 0, cur = i;
            while (cur != -1) {
                path[path_len++] = cur;
                cur = prev[cur];
            }
            /* Print in reverse */
            for (int j = path_len - 1; j >= 0; j--) {
                printf("%s", stadiums[path[j]]);
                if (j > 0) printf(" -> ");
            }
        }
        printf("\n");
    }
}

/* ================================================================
   UTILITY: LOAD SAMPLE DATA
   Pre-loads 6 teams with match results for demonstration
   ================================================================ */
void load_sample_data() {
    /* Team data: name, played, win, draw, loss, gf, ga, points */
    char *names[] = {
        "Arsenal FC", "Chelsea FC", "Liverpool FC",
        "Man City", "Man United", "Tottenham"
    };
    int data[][7] = {
        /* P   W   D   L  GF  GA  Pts */
        {  6,  4,  1,  1, 14,  7,  13 },
        {  6,  3,  2,  1, 10,  8,  11 },
        {  6,  3,  1,  2, 12,  9,  10 },
        {  6,  4,  0,  2, 15,  8,  12 },
        {  6,  1,  2,  3,  7, 13,   5 },
        {  6,  2,  0,  4,  8, 14,   6 }
    };

    int n = 6;
    for (int i = 0; i < n; i++) {
        strcpy(teams[i].name,         names[i]);
        teams[i].played       = data[i][0];
        teams[i].win          = data[i][1];
        teams[i].draw         = data[i][2];
        teams[i].loss         = data[i][3];
        teams[i].goals_for    = data[i][4];
        teams[i].goals_against= data[i][5];
        teams[i].points       = data[i][6];
    }
    team_count = n;
}

/* ================================================================
   UTILITY: FIND TEAM by name (case-sensitive)
   Returns index if found, -1 if not found
   ================================================================ */
int find_team(char name[]) {
    for (int i = 0; i < team_count; i++) {
        if (strcmp(teams[i].name, name) == 0)
            return i;
    }
    return -1;
}

/* ================================================================
   UTILITY: PRINT LINE
   Prints a decorative line of given character and length
   ================================================================ */
void print_line(char ch, int len) {
    printf("   ");
    for (int i = 0; i < len; i++) printf("%c", ch);
    printf("\n");
}
