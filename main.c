#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int value;
    int next;
    int alive;
} Node;

typedef struct BucketEntry {
    char key[65];
    int head;
    int tail;
    int used;
    int next;
} BucketEntry;

#define HASH_SIZE 262139
#define MAX_ENTRIES 100000

static int htable[HASH_SIZE];
static BucketEntry entries[MAX_ENTRIES];
static Node nodes[MAX_ENTRIES];
static int entry_cnt = 0, node_cnt = 0;

static unsigned hash_str(const char *s) {
    unsigned long long h = 1469598103934665603ULL;
    while (*s) h = (h ^ (unsigned char)*s++) * 1099511628211ULL;
    return (unsigned)(h % HASH_SIZE);
}

static int find_entry(const char *key) {
    unsigned h = hash_str(key);
    for (int i = htable[h]; i != -1; i = entries[i].next) {
        if (strcmp(entries[i].key, key) == 0) return i;
    }
    return -1;
}

static int get_entry(const char *key) {
    int idx = find_entry(key);
    if (idx != -1) return idx;
    idx = entry_cnt++;
    strcpy(entries[idx].key, key);
    entries[idx].head = entries[idx].tail = -1;
    entries[idx].used = 1;
    unsigned h = hash_str(key);
    entries[idx].next = htable[h];
    htable[h] = idx;
    return idx;
}

static void insert_value(const char *key, int value) {
    int e = get_entry(key);
    int id = node_cnt++;
    nodes[id].value = value;
    nodes[id].next = -1;
    nodes[id].alive = 1;
    if (entries[e].tail != -1) nodes[entries[e].tail].next = id;
    else entries[e].head = id;
    entries[e].tail = id;
}

static void delete_value(const char *key, int value) {
    int e = find_entry(key);
    if (e == -1) return;
    int prev = -1;
    for (int cur = entries[e].head; cur != -1; prev = cur, cur = nodes[cur].next) {
        if (nodes[cur].alive && nodes[cur].value == value) {
            nodes[cur].alive = 0;
            if (prev != -1) nodes[prev].next = nodes[cur].next;
            else entries[e].head = nodes[cur].next;
            if (entries[e].tail == cur) entries[e].tail = prev;
            return;
        }
    }
}

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    for (int i = 0; i < HASH_SIZE; ++i) htable[i] = -1;
    int n;
    if (scanf("%d", &n) != 1) return 0;
    char op[16], key[65];
    for (int i = 0; i < n; ++i) {
        scanf("%15s", op);
        if (op[0] == 'i') {
            int v;
            scanf("%64s %d", key, &v);
            insert_value(key, v);
        } else if (op[0] == 'd') {
            int v;
            scanf("%64s %d", key, &v);
            delete_value(key, v);
        } else {
            scanf("%64s", key);
            int e = find_entry(key);
            if (e == -1 || entries[e].head == -1) {
                puts("null");
                continue;
            }
            int cnt = 0;
            for (int cur = entries[e].head; cur != -1; cur = nodes[cur].next) ++cnt;
            int *vals = (int *)malloc(sizeof(int) * cnt);
            int j = 0;
            for (int cur = entries[e].head; cur != -1; cur = nodes[cur].next) vals[j++] = nodes[cur].value;
            qsort(vals, cnt, sizeof(int), cmp_int);
            for (int k = 0; k < cnt; ++k) {
                if (k) putchar(' ');
                printf("%d", vals[k]);
            }
            putchar('\n');
            free(vals);
        }
    }
    return 0;
}
