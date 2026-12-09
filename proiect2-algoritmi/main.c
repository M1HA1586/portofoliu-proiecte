/*
 * Algorithms and Data Structures demo
 * - Bubble sort
 * - Quick sort
 * - Binary search
 * - Stack (balanced brackets checker)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- input helpers ---------- */

static void read_line(const char *prompt, char *buf, size_t n) {
    printf("%s", prompt);
    if (!fgets(buf, (int)n, stdin)) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static int read_int(const char *prompt) {
    char buf[32];
    read_line(prompt, buf, sizeof buf);
    return atoi(buf);
}

/* Reads n integers from the user into a freshly allocated array. */
static int *read_array(int *n) {
    *n = read_int("How many numbers? ");
    if (*n <= 0) {
        printf("Invalid size.\n");
        return NULL;
    }
    int *a = malloc((size_t)(*n) * sizeof(int));
    if (!a) {
        printf("Out of memory.\n");
        return NULL;
    }
    for (int i = 0; i < *n; i++) {
        char prompt[32];
        snprintf(prompt, sizeof prompt, "a[%d] = ", i);
        a[i] = read_int(prompt);
    }
    return a;
}

static void print_array(const int *a, int n) {
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

/* ---------- sorting ---------- */

static void bubble_sort(int *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break; /* already sorted */
    }
}

static void quick_sort(int *a, int lo, int hi) {
    if (lo >= hi) return;
    int pivot = a[hi];
    int i = lo - 1;
    for (int j = lo; j < hi; j++) {
        if (a[j] <= pivot) {
            i++;
            int tmp = a[i];
            a[i] = a[j];
            a[j] = tmp;
        }
    }
    int tmp = a[i + 1];
    a[i + 1] = a[hi];
    a[hi] = tmp;
    quick_sort(a, lo, i);
    quick_sort(a, i + 2, hi);
}

/* ---------- binary search (array must be sorted) ---------- */

static int binary_search(const int *a, int n, int x) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == x) return mid;
        if (a[mid] < x) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

/* ---------- stack: balanced brackets ---------- */

typedef struct {
    char *data;
    int top;
    int capacity;
} Stack;

static int stack_init(Stack *s, int capacity) {
    s->data = malloc((size_t)capacity);
    s->top = -1;
    s->capacity = capacity;
    return s->data != NULL;
}

static void stack_free(Stack *s) {
    free(s->data);
    s->data = NULL;
}

static void stack_push(Stack *s, char c) { s->data[++s->top] = c; }
static char stack_pop(Stack *s) { return s->data[s->top--]; }
static int stack_empty(const Stack *s) { return s->top == -1; }

static int brackets_balanced(const char *text) {
    Stack s;
    if (!stack_init(&s, (int)strlen(text) + 1)) return 0;
    int ok = 1;
    for (const char *p = text; *p && ok; p++) {
        char c = *p;
        if (c == '(' || c == '[' || c == '{') {
            stack_push(&s, c);
        } else if (c == ')' || c == ']' || c == '}') {
            if (stack_empty(&s)) {
                ok = 0;
            } else {
                char open = stack_pop(&s);
                if ((c == ')' && open != '(') ||
                    (c == ']' && open != '[') ||
                    (c == '}' && open != '{'))
                    ok = 0;
            }
        }
    }
    if (!stack_empty(&s)) ok = 0;
    stack_free(&s);
    return ok;
}

/* ---------- menu actions ---------- */

static void action_sort(int use_quick) {
    int n;
    int *a = read_array(&n);
    if (!a) return;
    if (use_quick) quick_sort(a, 0, n - 1);
    else bubble_sort(a, n);
    printf("Sorted: ");
    print_array(a, n);
    free(a);
}

static void action_search(void) {
    int n;
    int *a = read_array(&n);
    if (!a) return;
    quick_sort(a, 0, n - 1);
    printf("Sorted array: ");
    print_array(a, n);
    int x = read_int("Value to search: ");
    int pos = binary_search(a, n, x);
    if (pos == -1) printf("%d was not found.\n", x);
    else printf("%d found at index %d (in the sorted array).\n", x, pos);
    free(a);
}

static void action_brackets(void) {
    char text[256];
    read_line("Enter an expression: ", text, sizeof text);
    printf(brackets_balanced(text) ? "Balanced.\n" : "NOT balanced.\n");
}

int main(void) {
    int option;
    do {
        printf("\n=== Algorithms and Data Structures ===\n");
        printf("1. Bubble sort\n");
        printf("2. Quick sort\n");
        printf("3. Binary search\n");
        printf("4. Balanced brackets (stack)\n");
        printf("0. Exit\n");
        option = read_int("Choose: ");
        switch (option) {
            case 1: action_sort(0); break;
            case 2: action_sort(1); break;
            case 3: action_search(); break;
            case 4: action_brackets(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (option != 0);
    return 0;
}
