/*
 * Student Management System
 * Console application: dynamic memory allocation + binary file storage.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define DATA_FILE "students.bin"

typedef struct {
    int id;
    char name[NAME_LEN];
    float grade;
} Student;

typedef struct {
    Student *items;
    size_t size;
    size_t capacity;
} StudentList;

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

static float read_float(const char *prompt) {
    char buf[32];
    read_line(prompt, buf, sizeof buf);
    return (float)atof(buf);
}

/* ---------- list management (dynamic memory) ---------- */

static void list_init(StudentList *l) {
    l->items = NULL;
    l->size = 0;
    l->capacity = 0;
}

static void list_free(StudentList *l) {
    free(l->items);
    list_init(l);
}

static int list_reserve(StudentList *l, size_t needed) {
    if (needed <= l->capacity) return 1;
    size_t new_cap = l->capacity ? l->capacity * 2 : 4;
    while (new_cap < needed) new_cap *= 2;
    Student *tmp = realloc(l->items, new_cap * sizeof(Student));
    if (!tmp) return 0;
    l->items = tmp;
    l->capacity = new_cap;
    return 1;
}

static int find_index(const StudentList *l, int id) {
    for (size_t i = 0; i < l->size; i++)
        if (l->items[i].id == id) return (int)i;
    return -1;
}

/* ---------- operations ---------- */

static void add_student(StudentList *l) {
    Student s;
    s.id = read_int("ID: ");
    if (s.id <= 0) {
        printf("Invalid ID.\n");
        return;
    }
    if (find_index(l, s.id) != -1) {
        printf("A student with this ID already exists.\n");
        return;
    }
    read_line("Name: ", s.name, sizeof s.name);
    if (s.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    s.grade = read_float("Grade (1-10): ");
    if (s.grade < 1.0f || s.grade > 10.0f) {
        printf("Grade must be between 1 and 10.\n");
        return;
    }
    if (!list_reserve(l, l->size + 1)) {
        printf("Out of memory.\n");
        return;
    }
    l->items[l->size++] = s;
    printf("Student added.\n");
}

static void print_all(const StudentList *l) {
    if (l->size == 0) {
        printf("The list is empty.\n");
        return;
    }
    printf("\n%-6s %-30s %-6s\n", "ID", "Name", "Grade");
    for (size_t i = 0; i < l->size; i++)
        printf("%-6d %-30s %-6.2f\n", l->items[i].id, l->items[i].name, l->items[i].grade);
}

static void search_student(const StudentList *l) {
    int id = read_int("ID to search: ");
    int idx = find_index(l, id);
    if (idx == -1)
        printf("Student not found.\n");
    else
        printf("Found: %d | %s | %.2f\n", l->items[idx].id, l->items[idx].name, l->items[idx].grade);
}

static void delete_student(StudentList *l) {
    int id = read_int("ID to delete: ");
    int idx = find_index(l, id);
    if (idx == -1) {
        printf("Student not found.\n");
        return;
    }
    for (size_t i = (size_t)idx; i + 1 < l->size; i++)
        l->items[i] = l->items[i + 1];
    l->size--;
    printf("Student deleted.\n");
}

static void show_average(const StudentList *l) {
    if (l->size == 0) {
        printf("The list is empty.\n");
        return;
    }
    float sum = 0;
    for (size_t i = 0; i < l->size; i++) sum += l->items[i].grade;
    printf("Average grade: %.2f\n", sum / (float)l->size);
}

/* ---------- binary file ---------- */

static void save_to_file(const StudentList *l) {
    FILE *f = fopen(DATA_FILE, "wb");
    if (!f) {
        printf("Cannot open %s for writing.\n", DATA_FILE);
        return;
    }
    fwrite(&l->size, sizeof(size_t), 1, f);
    fwrite(l->items, sizeof(Student), l->size, f);
    fclose(f);
    printf("Saved %zu student(s) to %s.\n", l->size, DATA_FILE);
}

static void load_from_file(StudentList *l) {
    FILE *f = fopen(DATA_FILE, "rb");
    if (!f) {
        printf("No saved data found (%s).\n", DATA_FILE);
        return;
    }
    size_t count = 0;
    if (fread(&count, sizeof(size_t), 1, f) != 1 || !list_reserve(l, count)) {
        printf("Failed to read the file.\n");
        fclose(f);
        return;
    }
    size_t read = fread(l->items, sizeof(Student), count, f);
    fclose(f);
    l->size = read;
    printf("Loaded %zu student(s) from %s.\n", l->size, DATA_FILE);
}

/* ---------- main ---------- */

static void print_menu(void) {
    printf("\n=== Student Management ===\n");
    printf("1. Add student\n");
    printf("2. List students\n");
    printf("3. Search by ID\n");
    printf("4. Delete student\n");
    printf("5. Average grade\n");
    printf("6. Save to file\n");
    printf("7. Load from file\n");
    printf("0. Exit\n");
}

int main(void) {
    StudentList list;
    list_init(&list);
    int option;

    do {
        print_menu();
        option = read_int("Choose: ");
        switch (option) {
            case 1: add_student(&list); break;
            case 2: print_all(&list); break;
            case 3: search_student(&list); break;
            case 4: delete_student(&list); break;
            case 5: show_average(&list); break;
            case 6: save_to_file(&list); break;
            case 7: load_from_file(&list); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid option.\n");
        }
    } while (option != 0);

    list_free(&list);
    return 0;
}
