#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAXN 300005
#define MAX_LOG 20

typedef struct {
    int parent;
    long long weight;
} UpEntry;

typedef struct {
    long long numerator;
    long long denominator;
    int user;
} FractionSlot;

typedef struct {
    int capacity;
    int *integer_slots;
    int num_integer_occupied;
    FractionSlot *non_integer_slots;
    int non_integer_count;
} Node;

typedef struct {
    bool in_S;
    int node;
    bool is_integer;
    int integer_pos;
    long long numerator;
    long long denominator;
} UserState;

typedef struct {
    long long leave_time;
    int user;
} SEntry;

int n, m, q;
int *cx;
int *ls;
Node nodes[MAXN];
UserState *user_state;

UpEntry up[MAXN][MAX_LOG];
int depth[MAXN];
long long dist[MAXN];

SEntry *S = NULL;
int s_capacity = 0;
int s_size = 0;
int s_index = 0;

long long gcd(long long a, long long b) {
    while (b) {
        long long t = b;
        b = a % b;
        a = t;
    }
    return a;
}

void dfs(int u, int p, long long w) {
    up[u][0].parent = p;
    up[u][0].weight = w;
    depth[u] = depth[p] + 1;
    dist[u] = dist[p] + w;

    for (int k = 1; k < MAX_LOG; k++) {
        int prev = up[u][k-1].parent;
        if (prev == -1) {
            up[u][k].parent = -1;
            up[u][k].weight = 0;
        } else {
            up[u][k].parent = up[prev][k-1].parent;
            up[u][k].weight = up[u][k-1].weight + up[prev][k-1].weight;
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) {
        int temp = u;
        u = v;
        v = temp;
    }

    for (int k = MAX_LOG-1; k >= 0; k--) {
        if (depth[u] - (1 << k) >= depth[v]) {
            u = up[u][k].parent;
        }
    }

    if (u == v) return u;

    for (int k = MAX_LOG-1; k >= 0; k--) {
        if (up[u][k].parent != up[v][k].parent) {
            u = up[u][k].parent;
            v = up[v][k].parent;
        }
    }

    return up[u][0].parent;
}

long long get_distance(int u, int v) {
    int a = lca(u, v);
    return dist[u] + dist[v] - 2 * dist[a];
}

void insert_into_S(int user, long long leave_time) {
    int left = s_index;
    int right = s_size;
    while (left < right) {
        int mid = (left + right) / 2;
        if (S[mid].leave_time <= leave_time) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    int pos = left;

    if (s_size >= s_capacity) {
        s_capacity = s_capacity == 0 ? 1 : s_capacity * 2;
        S = realloc(S, s_capacity * sizeof(SEntry));
    }

    if (pos < s_size) {
        memmove(&S[pos+1], &S[pos], (s_size - pos) * sizeof(SEntry));
    }
    S[pos].leave_time = leave_time;
    S[pos].user = user;
    s_size++;
}

int main() {
    scanf("%d %d %d", &n, &m, &q);

    cx = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        scanf("%d", &cx[i]);
    }

    ls = malloc(m * sizeof(int));
    for (int i = 0; i < m; i++) {
        scanf("%d", &ls[i]);
    }

    for (int i = 0; i < n; i++) {
        depth[i] = -1;
        for (int k = 0; k < MAX_LOG; k++) {
            up[i][k].parent = -1;
            up[i][k].weight = 0;
        }
    }

    depth[0] = 0;
    dist[0] = 0;
    for (int i = 0; i < n-1; i++) {
        int x, y, w;
        scanf("%d %d %d", &x, &y, &w);
        dfs(y, x, w);
    }

    for (int i = 0; i < n; i++) {
        nodes[i].capacity = cx[i];
        nodes[i].integer_slots = malloc((cx[i] + 1) * sizeof(int));
        for (int j = 0; j <= cx[i]; j++) {
            nodes[i].integer_slots[j] = -1;
        }
        nodes[i].num_integer_occupied = 0;
        nodes[i].non_integer_slots = NULL;
        nodes[i].non_integer_count = 0;
    }

    user_state = malloc(m * sizeof(UserState));
    for (int i = 0; i < m; i++) {
        user_state[i].in_S = true;
        user_state[i].node = -1;
    }

    for (int i = 0; i < q; i++) {
        int op;
        scanf("%d", &op);
        if (op == 0) { // Park
            int s, x, p;
            scanf("%d %d %d", &s, &x, &p);

            Node *node = &nodes[x];
            int best_p = -1;
            int min_diff = node->capacity + 1;

            if (node->num_integer_occupied < node->capacity) {
                for (int candidate = 1; candidate <= node->capacity; candidate++) {
                    if (node->integer_slots[candidate] == -1) {
                        int diff = abs(candidate - p);
                        if (diff < min_diff || (diff == min_diff && candidate < best_p)) {
                            min_diff = diff;
                            best_p = candidate;
                        }
                    }
                }
            }

            if (best_p != -1) {
                node->integer_slots[best_p] = s;
                node->num_integer_occupied++;
                user_state[s].in_S = false;
                user_state[s].node = x;
                user_state[s].is_integer = true;
                user_state[s].integer_pos = best_p;
                printf("%d parked at (%d, %d)\n", s, x, best_p);
            } else {
                int q;
                long long numerator, denominator;
                if (p != 1) {
                    q = p - 1;
                    numerator = p + q;
                    denominator = 2;
                } else {
                    q = 2;
                    numerator = p + q;
                    denominator = 2;
                }

                long long g = gcd(numerator, denominator);
                numerator /= g;
                denominator /= g;

                FractionSlot new_slot;
                new_slot.numerator = numerator;
                new_slot.denominator = denominator;
                new_slot.user = s;

                node->non_integer_count++;
                node->non_integer_slots = realloc(node->non_integer_slots, node->non_integer_count * sizeof(FractionSlot));
                node->non_integer_slots[node->non_integer_count - 1] = new_slot;

                user_state[s].in_S = false;
                user_state[s].node = x;
                user_state[s].is_integer = false;
                user_state[s].integer_pos = 0;
                user_state[s].numerator = numerator;
                user_state[s].denominator = denominator;

                if (denominator == 1) {
                    printf("%d parked at (%d, %lld)\n", s, x, numerator);
                } else {
                    printf("%d parked at (%d, %lld/%lld)\n", s, x, numerator, denominator);
                }
            }
        } else if (op == 1) { // Move
            int s, y, p;
            scanf("%d %d %d", &s, &y, &p);

            UserState *u = &user_state[s];
            if (u->node == y) {
                printf("%d moved to %d in 0 seconds.\n", s, y);
                continue;
            }

            long long distance = get_distance(u->node, y);
            printf("%d moved to %d in %lld seconds.\n", s, y, distance);

            Node *x_node = &nodes[u->node];
            if (u->is_integer) {
                x_node->integer_slots[u->integer_pos] = -1;
                x_node->num_integer_occupied--;
            } else {
                for (int i = 0; i < x_node->non_integer_count; i++) {
                    if (x_node->non_integer_slots[i].user == s) {
                        memmove(&x_node->non_integer_slots[i], &x_node->non_integer_slots[i+1], (x_node->non_integer_count - i - 1) * sizeof(FractionSlot));
                        x_node->non_integer_count--;
                        break;
                    }
                }
            }

            Node *y_node = &nodes[y];
            int best_p_y = -1;
            int min_diff_y = y_node->capacity + 1;

            if (y_node->num_integer_occupied < y_node->capacity) {
                for (int candidate = 1; candidate <= y_node->capacity; candidate++) {
                    if (y_node->integer_slots[candidate] == -1) {
                        int diff = abs(candidate - p);
                        if (diff < min_diff_y || (diff == min_diff_y && candidate < best_p_y)) {
                            min_diff_y = diff;
                            best_p_y = candidate;
                        }
                    }
                }
            }

            if (best_p_y != -1) {
                y_node->integer_slots[best_p_y] = s;
                y_node->num_integer_occupied++;
                user_state[s].in_S = false;
                user_state[s].node = y;
                user_state[s].is_integer = true;
                user_state[s].integer_pos = best_p_y;
            } else {
                int q_y;
                long long numerator_y, denominator_y;
                if (p != 1) {
                    q_y = p - 1;
                    numerator_y = p + q_y;
                } else {
                    q_y = 2;
                    numerator_y = p + q_y;
                }
                denominator_y = 2;

                long long g = gcd(numerator_y, denominator_y);
                numerator_y /= g;
                denominator_y /= g;

                FractionSlot new_slot;
                new_slot.numerator = numerator_y;
                new_slot.denominator = denominator_y;
                new_slot.user = s;

                y_node->non_integer_count++;
                y_node->non_integer_slots = realloc(y_node->non_integer_slots, y_node->non_integer_count * sizeof(FractionSlot));
                y_node->non_integer_slots[y_node->non_integer_count - 1] = new_slot;

                user_state[s].in_S = false;
                user_state[s].node = y;
                user_state[s].is_integer = false;
                user_state[s].integer_pos = 0;
                user_state[s].numerator = numerator_y;
                user_state[s].denominator = denominator_y;
            }
        } else if (op == 2) { // Clear
            int x;
            long long t;
            scanf("%d %lld", &x, &t);

            Node *node = &nodes[x];
            for (int p = 1; p <= node->capacity; p++) {
                if (node->integer_slots[p] != -1) {
                    int s = node->integer_slots[p];
                    insert_into_S(s, t + ls[s]);
                    user_state[s].in_S = true;
                    node->integer_slots[p] = -1;
                }
            }
            node->num_integer_occupied = 0;

            for (int i = 0; i < node->non_integer_count; i++) {
                int s = node->non_integer_slots[i].user;
                insert_into_S(s, t + ls[s]);
                user_state[s].in_S = true;
            }
            node->non_integer_count = 0;
            free(node->non_integer_slots);
            node->non_integer_slots = NULL;
        } else if (op == 3) { // Rearrange
            int x;
            long long t;
            scanf("%d %lld", &x, &t);

            Node *node = &nodes[x];
            int count = 0;
            for (int i = 0; i < node->non_integer_count; i++) {
                int s = node->non_integer_slots[i].user;
                insert_into_S(s, t + ls[s]);
                user_state[s].in_S = true;
                count++;
            }
            node->non_integer_count = 0;
            free(node->non_integer_slots);
            node->non_integer_slots = NULL;
            printf("Rearranged %d bikes in %d.\n", count, x);
        } else if (op == 4) { // Fetch
            long long t;
            scanf("%lld", &t);
            int count = 0;
            while (s_index < s_size && S[s_index].leave_time <= t) {
                count++;
                s_index++;
            }
            printf("At %lld, %d bikes was fetched.\n", t, count);
        } else if (op == 5) { // Rebuild
            // Bonus, not implemented
        }
    }

    free(cx);
    free(ls);
    for (int i = 0; i < n; i++) {
        free(nodes[i].integer_slots);
        free(nodes[i].non_integer_slots);
    }
    free(user_state);
    free(S);

    return 0;
}
