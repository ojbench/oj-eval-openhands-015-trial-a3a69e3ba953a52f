#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 131071
#define POOL_SIZE 100000
#define MAX_INDEX 65

typedef struct Node {
    char key[MAX_INDEX];
    int value;
    struct Node *next;
} Node;

typedef struct Entry {
    char *key;
    Node *head;
    Node *tail;
    struct Entry *next;
} Entry;

static Entry *table[HASH_SIZE];
static Node node_pool[POOL_SIZE];
static int node_used = 0;

static unsigned hash_key(const char *s) {
    unsigned long long h = 1469598103934665603ULL;
    while (*s) h = (h ^ (unsigned char)*s++) * 1099511628211ULL;
    return (unsigned)(h % HASH_SIZE);
}

static Entry *find_entry(const char *key) {
    unsigned h = hash_key(key);
    for (Entry *e = table[h]; e; e = e->next) if (strcmp(e->key, key) == 0) return e;
    return NULL;
}

static Entry *get_entry(const char *key) {
    unsigned h = hash_key(key);
    Entry *e = find_entry(key);
    if (e) return e;
    e = (Entry *)malloc(sizeof(Entry));
    e->key = (char *)malloc(strlen(key) + 1);
    strcpy(e->key, key);
    e->head = e->tail = NULL;
    e->next = table[h];
    table[h] = e;
    return e;
}

static void insert_value(const char *key, int value) {
    Entry *e = get_entry(key);
    Node *n = &node_pool[node_used++];
    strcpy(n->key, key);
    n->value = value;
    n->next = NULL;
    if (e->tail) e->tail->next = n; else e->head = n;
    e->tail = n;
}

static void delete_value(const char *key, int value) {
    Entry *e = find_entry(key);
    if (!e) return;
    Node *prev = NULL, *cur = e->head;
    while (cur) {
        if (cur->value == value) {
            if (prev) prev->next = cur->next; else e->head = cur->next;
            if (e->tail == cur) e->tail = prev;
            break;
        }
        prev = cur;
        cur = cur->next;
    }
}

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    char op[16], key[MAX_INDEX];
    for (int i = 0; i < n; ++i) {
        scanf("%15s", op);
        if (op[0] == 'i') {
            int value;
            scanf("%64s %d", key, &value);
            insert_value(key, value);
        } else if (op[0] == 'd') {
            int value;
            scanf("%64s %d", key, &value);
            delete_value(key, value);
        } else {
            scanf("%64s", key);
            Entry *e = find_entry(key);
            if (!e || !e->head) {
                puts("null");
                continue;
            }
            int cnt = 0;
            for (Node *cur = e->head; cur; cur = cur->next) ++cnt;
            int *vals = (int *)malloc(sizeof(int) * cnt);
            int j = 0;
            for (Node *cur = e->head; cur; cur = cur->next) vals[j++] = cur->value;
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
