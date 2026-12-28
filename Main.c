#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NUM_SUBJECTS 5
#define ROLL_LEN 20
#define NAME_LEN 50
#define DATA_FILE "students.txt"

struct Date {
    int day;
    int month;
    int year;
};

struct Student {
    char rollNo[ROLL_LEN];
    char name[NAME_LEN];
    struct Date dob;
    float marks[NUM_SUBJECTS];
    float gpa;
};

/* Helper prototypes */
static void clearInputBuffer(void);
static int readLine(char *buffer, int size);
static int isValidDate(int day, int month, int year);
static int markToGradePoint(float mark);
static int inputName(struct Student *s);
static int inputDate(struct Date *d);
static int inputMarks(struct Student *s);

/* Core project functions */
void computeGPA(struct Student *s);
int addStudent(struct Student *students, int *count, int maxStudents);
struct Student *searchStudent(struct Student *students, int count, const char *rollNo);
void updateStudent(struct Student *s);
void displayStudent(const struct Student *s);
void displayAllStudents(const struct Student *students, int count);
int saveToFile(const struct Student *students, int count, const char *filename);
int loadFromFile(struct Student *students, int maxStudents, const char *filename);

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard leftover characters */
    }
}

static int readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return 0;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else if (!feof(stdin)) {
        clearInputBuffer();
    }
    return 1;
}

static int isValidDate(int day, int month, int year) {
    if (year < 1900 || year > 2026 || month < 1 || month > 12) {
        return 0;
    }
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap) {
        daysInMonth[2] = 29;
    }
    return day >= 1 && day <= daysInMonth[month];
}

static int markToGradePoint(float mark) {
    if (mark >= 90.0f) return 10;
    if (mark >= 80.0f) return 9;
    if (mark >= 70.0f) return 8;
    if (mark >= 60.0f) return 7;
    if (mark >= 50.0f) return 6;
    if (mark >= 40.0f) return 5;
    return 0;
}

void computeGPA(struct Student *s) {
    int totalPoints = 0;
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        totalPoints += markToGradePoint(s->marks[i]);
    }
    s->gpa = (float)totalPoints / NUM_SUBJECTS;
}

static int inputName(struct Student *s) {
    while (1) {
        printf("Enter Student Name: ");
        if (!readLine(s->name, sizeof(s->name))) {
            return 0;
        }
        if (s->name[0] != '\0' && strchr(s->name, '|') == NULL) {
            return 1;
        }
        printf("Invalid name (cannot be empty or contain '|').\n");
    }
}

static int inputDate(struct Date *d) {
    while (1) {
        printf("Enter Date of Birth (DD MM YYYY): ");
        int status = scanf("%d %d %d", &d->day, &d->month, &d->year);
        if (status == EOF) {
            return 0;
        }
        if (status == 3) {
            clearInputBuffer();
            if (isValidDate(d->day, d->month, d->year)) {
                return 1;
            }
        } else {
            clearInputBuffer();
        }
        printf("Invalid date. Enter a valid calendar date as DD MM YYYY.\n");
    }
}

static int inputMarks(struct Student *s) {
    printf("Enter marks for %d subjects (0 to 100):\n", NUM_SUBJECTS);
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        while (1) {
            printf("  Subject %d: ", i + 1);
            int status = scanf("%f", &s->marks[i]);
            if (status == EOF) {
                return 0;
            }
            if (status == 1) {
                clearInputBuffer();
                if (s->marks[i] >= 0.0f && s->marks[i] <= 100.0f) {
                    break;
                }
            } else {
                clearInputBuffer();
            }
            printf("  Invalid mark. Enter a value between 0 and 100.\n");
        }
    }
    return 1;
}

struct Student *searchStudent(struct Student *students, int count, const char *rollNo) {
    for (int i = 0; i < count; i++) {
        struct Student *current = &students[i];
        if (strcmp(current->rollNo, rollNo) == 0) {
            return current;
        }
    }
    return NULL;
}

int addStudent(struct Student *students, int *count, int maxStudents) {
    if (*count >= maxStudents) {
        printf("Storage full (maximum %d students).\n", maxStudents);
        return 0;
    }

    char roll[ROLL_LEN];
    printf("Enter Roll Number: ");
    if (!readLine(roll, sizeof(roll))) {
        return 0;
    }
    if (roll[0] == '\0' || strpbrk(roll, " \t|") != NULL) {
        printf("Invalid roll number (cannot be empty or contain spaces or '|').\n");
        return 0;
    }
    if (searchStudent(students, *count, roll) != NULL) {
        printf("Student with roll number '%s' already exists.\n", roll);
        return 0;
    }

    struct Student *s = &students[*count];
    strcpy(s->rollNo, roll);

    if (!inputName(s) || !inputDate(&s->dob) || !inputMarks(s)) {
        printf("Record entry cancelled.\n");
        return 0;
    }

    computeGPA(s);
    (*count)++;
    printf("Student '%s' added successfully. GPA: %.2f / 10.00\n", s->name, s->gpa);
    return 1;
}

void updateStudent(struct Student *s) {
    int opt;
    printf("\n--- Updating %s (%s) ---\n", s->name, s->rollNo);
    printf("1. Update Name\n");
    printf("2. Update Date of Birth\n");
    printf("3. Update Subject Marks (recomputes GPA)\n");
    printf("4. Update All Details\n");
    printf("Choose option: ");

    if (scanf("%d", &opt) != 1) {
        clearInputBuffer();
        printf("Invalid option.\n");
        return;
    }
    clearInputBuffer();

    switch (opt) {
        case 1:
            if (!inputName(s)) return;
            break;
        case 2:
            if (!inputDate(&s->dob)) return;
            break;
        case 3:
            if (!inputMarks(s)) return;
            computeGPA(s);
            break;
        case 4:
            if (!inputName(s) || !inputDate(&s->dob) || !inputMarks(s)) return;
            computeGPA(s);
            break;
        default:
            printf("Invalid option.\n");
            return;
    }
    printf("Record updated successfully. Current GPA: %.2f / 10.00\n", s->gpa);
}

void displayStudent(const struct Student *s) {
    float total = 0.0f;
    printf("\n----------------------------------------\n");
    printf("Roll No : %s\n", s->rollNo);
    printf("Name    : %s\n", s->name);
    printf("DOB     : %02d-%02d-%04d\n", s->dob.day, s->dob.month, s->dob.year);
    printf("Marks   : ");
    for (int i = 0; i < NUM_SUBJECTS; i++) {
        printf("%.2f", s->marks[i]);
        total += s->marks[i];
        if (i < NUM_SUBJECTS - 1) {
            printf(", ");
        }
    }
    printf("\nAverage : %.2f%%\n", total / NUM_SUBJECTS);
    printf("GPA     : %.2f / 10.00\n", s->gpa);
    printf("----------------------------------------\n");
}

void displayAllStudents(const struct Student *students, int count) {
    if (count == 0) {
        printf("No student records available.\n");
        return;
    }
    printf("\nShowing %d student record(s):\n", count);
    for (int i = 0; i < count; i++) {
        displayStudent(&students[i]);
    }
}

int saveToFile(const struct Student *students, int count, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file for saving");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        const struct Student *s = &students[i];
        fprintf(fp, "%s|%s|%d %d %d|",
                s->rollNo, s->name, s->dob.day, s->dob.month, s->dob.year);
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            fprintf(fp, "%.2f", s->marks[j]);
            if (j < NUM_SUBJECTS - 1) {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "|%.2f\n", s->gpa);
    }

    if (fclose(fp) != 0) {
        perror("Error closing file after saving");
        return 0;
    }

    printf("Saved %d record(s) to '%s'.\n", count, filename);
    return 1;
}

int loadFromFile(struct Student *students, int maxStudents, const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("No existing file '%s' found. Starting with 0 records.\n", filename);
        return 0;
    }

    int count = 0;
    while (count < maxStudents) {
        struct Student temp;
        int matched = fscanf(fp, " %19[^|]|%49[^|]|%d %d %d|",
                             temp.rollNo, temp.name,
                             &temp.dob.day, &temp.dob.month, &temp.dob.year);
        if (matched == EOF) {
            break;
        }
        if (matched != 5) {
            printf("Warning: Stopped loading due to malformed line %d.\n", count + 1);
            break;
        }

        int marksOk = 1;
        for (int j = 0; j < NUM_SUBJECTS; j++) {
            if (fscanf(fp, "%f", &temp.marks[j]) != 1) {
                marksOk = 0;
                break;
            }
        }
        if (!marksOk || fscanf(fp, " |%f", &temp.gpa) != 1) {
            printf("Warning: Stopped loading due to incomplete marks/GPA at line %d.\n", count + 1);
            break;
        }

        computeGPA(&temp);
        students[count++] = temp;
    }

    if (count == maxStudents) {
        printf("Notice: Reached maximum capacity (%d records).\n", maxStudents);
    }

    if (fclose(fp) != 0) {
        perror("Error closing file after loading");
    }

    printf("Loaded %d record(s) from '%s'.\n", count, filename);
    return count;
}

int main(void) {
    struct Student students[MAX_STUDENTS];
    int count = loadFromFile(students, MAX_STUDENTS, DATA_FILE);
    int choice = 0;

    do {
        printf("\n=== Student Record System ===\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Students\n");
        printf("3. Search Student by Roll Number\n");
        printf("4. Update Student Record\n");
        printf("5. Save Records to File\n");
        printf("6. Load Records from File\n");
        printf("7. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                printf("\nEnd of input reached. Exiting.\n");
                break;
            }
            clearInputBuffer();
            printf("Invalid input. Enter a number from 1 to 7.\n");
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                addStudent(students, &count, MAX_STUDENTS);
                break;
            case 2:
                displayAllStudents(students, count);
                break;
            case 3: {
                char roll[ROLL_LEN];
                printf("Enter Roll Number to search: ");
                if (readLine(roll, sizeof(roll))) {
                    struct Student *found = searchStudent(students, count, roll);
                    if (found != NULL) {
                        displayStudent(found);
                    } else {
                        printf("Student '%s' not found.\n", roll);
                    }
                }
                break;
            }
            case 4: {
                char roll[ROLL_LEN];
                printf("Enter Roll Number to update: ");
                if (readLine(roll, sizeof(roll))) {
                    struct Student *found = searchStudent(students, count, roll);
                    if (found != NULL) {
                        updateStudent(found);
                    } else {
                        printf("Student '%s' not found.\n", roll);
                    }
                }
                break;
            }
            case 5:
                saveToFile(students, count, DATA_FILE);
                break;
            case 6:
                count = loadFromFile(students, MAX_STUDENTS, DATA_FILE);
                break;
            case 7: {
                char ans;
                printf("Save records to '%s' before exiting? (y/n): ", DATA_FILE);
                if (scanf(" %c", &ans) == 1 && (ans == 'y' || ans == 'Y')) {
                    saveToFile(students, count, DATA_FILE);
                }
                printf("Exiting program.\n");
                break;
            }
            default:
                printf("Invalid choice. Please enter a number from 1 to 7.\n");
                break;
        }
    } while (choice != 7);

    return 0;
}
