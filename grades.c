/*
 * Student Grade Manager
 * Author: Amin Hanayshi
 *
 * A menu-driven console program to add, list, search, sort and delete
 * students, compute averages and letter grades, and save everything to a file.
 * Concepts: structs, arrays, functions, file I/O, sorting, input validation.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define NAME_LEN 50
#define DATA_FILE "students.txt"

typedef struct {
    int id;
    char name[NAME_LEN];
    float midterm;
    float final_exam;
    float homework;
} Student;

static Student students[MAX_STUDENTS];
static int count = 0;

/* Weighted average: 30% midterm, 50% final, 20% homework */
float average(const Student *s) {
    return s->midterm * 0.3f + s->final_exam * 0.5f + s->homework * 0.2f;
}

const char *letter_grade(float avg) {
    if (avg >= 90) return "AA";
    if (avg >= 85) return "BA";
    if (avg >= 80) return "BB";
    if (avg >= 75) return "CB";
    if (avg >= 70) return "CC";
    if (avg >= 60) return "DC";
    if (avg >= 50) return "DD";
    return "FF";
}

void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int read_int(const char *prompt) {
    int x;
    printf("%s", prompt);
    while (scanf("%d", &x) != 1) {
        clear_line();
        printf("Invalid number, try again: ");
    }
    clear_line();
    return x;
}

float read_score(const char *prompt) {
    float x;
    printf("%s", prompt);
    while (scanf("%f", &x) != 1 || x < 0 || x > 100) {
        clear_line();
        printf("Score must be 0-100, try again: ");
    }
    clear_line();
    return x;
}

int find_index(int id) {
    for (int i = 0; i < count; i++)
        if (students[i].id == id) return i;
    return -1;
}

void add_student(void) {
    if (count >= MAX_STUDENTS) { printf("List is full.\n"); return; }
    Student s;
    s.id = read_int("Student ID: ");
    if (find_index(s.id) != -1) { printf("This ID already exists.\n"); return; }
    printf("Name: ");
    if (!fgets(s.name, NAME_LEN, stdin)) return;
    s.name[strcspn(s.name, "\n")] = '\0';
    s.midterm = read_score("Midterm (0-100): ");
    s.final_exam = read_score("Final (0-100): ");
    s.homework = read_score("Homework (0-100): ");
    students[count++] = s;
    printf("Added. Average = %.2f (%s)\n", average(&s), letter_grade(average(&s)));
}

void print_header(void) {
    printf("%-8s %-22s %7s %7s %7s %7s %5s\n",
           "ID", "Name", "Mid", "Final", "HW", "Avg", "Grade");
    printf("---------------------------------------------------------------------\n");
}

void print_student(const Student *s) {
    float a = average(s);
    printf("%-8d %-22s %7.1f %7.1f %7.1f %7.2f %5s\n",
           s->id, s->name, s->midterm, s->final_exam, s->homework, a, letter_grade(a));
}

void list_students(void) {
    if (count == 0) { printf("No students yet.\n"); return; }
    print_header();
    for (int i = 0; i < count; i++) print_student(&students[i]);
}

void search_student(void) {
    int i = find_index(read_int("ID to search: "));
    if (i == -1) { printf("Not found.\n"); return; }
    print_header();
    print_student(&students[i]);
}

void delete_student(void) {
    int i = find_index(read_int("ID to delete: "));
    if (i == -1) { printf("Not found.\n"); return; }
    for (int j = i; j < count - 1; j++) students[j] = students[j + 1];
    count--;
    printf("Deleted.\n");
}

int compare_avg_desc(const void *a, const void *b) {
    float x = average((const Student *)a), y = average((const Student *)b);
    return (x < y) - (x > y);
}

void sort_by_average(void) {
    qsort(students, count, sizeof(Student), compare_avg_desc);
    printf("Sorted by average (highest first).\n");
    list_students();
}

void statistics(void) {
    if (count == 0) { printf("No students yet.\n"); return; }
    float sum = 0, best = -1, worst = 101;
    int best_i = 0, worst_i = 0, passed = 0;
    for (int i = 0; i < count; i++) {
        float a = average(&students[i]);
        sum += a;
        if (a > best) { best = a; best_i = i; }
        if (a < worst) { worst = a; worst_i = i; }
        if (a >= 50) passed++;
    }
    printf("Students     : %d\n", count);
    printf("Class average: %.2f\n", sum / count);
    printf("Highest      : %s (%.2f)\n", students[best_i].name, best);
    printf("Lowest       : %s (%.2f)\n", students[worst_i].name, worst);
    printf("Pass rate    : %.1f%%\n", 100.0f * passed / count);
}

void save_file(void) {
    FILE *f = fopen(DATA_FILE, "w");
    if (!f) { printf("Could not open file.\n"); return; }
    for (int i = 0; i < count; i++)
        fprintf(f, "%d;%s;%.2f;%.2f;%.2f\n", students[i].id, students[i].name,
                students[i].midterm, students[i].final_exam, students[i].homework);
    fclose(f);
    printf("Saved %d students to %s\n", count, DATA_FILE);
}

void load_file(void) {
    FILE *f = fopen(DATA_FILE, "r");
    if (!f) return;
    count = 0;
    Student s;
    while (count < MAX_STUDENTS &&
           fscanf(f, "%d;%49[^;];%f;%f;%f\n", &s.id, s.name,
                  &s.midterm, &s.final_exam, &s.homework) == 5) {
        students[count++] = s;
    }
    fclose(f);
    printf("Loaded %d students from %s\n", count, DATA_FILE);
}

int main(void) {
    load_file();
    for (;;) {
        printf("\n===== Student Grade Manager =====\n"
               "1) Add student\n2) List students\n3) Search by ID\n"
               "4) Delete student\n5) Sort by average\n6) Statistics\n"
               "7) Save\n0) Save and exit\n");
        switch (read_int("Choice: ")) {
            case 1: add_student(); break;
            case 2: list_students(); break;
            case 3: search_student(); break;
            case 4: delete_student(); break;
            case 5: sort_by_average(); break;
            case 6: statistics(); break;
            case 7: save_file(); break;
            case 0: save_file(); printf("Bye!\n"); return 0;
            default: printf("Unknown option.\n");
        }
    }
}
