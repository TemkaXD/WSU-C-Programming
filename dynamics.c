#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, const char *name, double grade, int year, int month, int day) {
    struct student *s = (struct student *)malloc(sizeof(struct student));
    if (s == NULL) {
        return NULL;
    }

    s->birthday = (struct date *)malloc(sizeof(struct date));
    if (s->birthday == NULL) {
        free(s);
        return NULL;
    }

    s->number = number;
    strncpy(s->name, name, 9);
    s->name[9] = '\0';
    s->grade = grade;
    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;
    s->next = NULL;

    return s;
}

int main(void) {
    struct student *s1 = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    struct student *s2 = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    struct student *s3 = create_student(202633333, "Lee", 2.98, 2006, 7, 21);
    struct student *s4 = create_student(0, "", 0.0, 0, 0, 0);

    if (s1 == NULL || s2 == NULL || s3 == NULL || s4 == NULL) {
        return 1;
    }

    scanf("%d %9s %lf", &s4->number, s4->name, &s4->grade);
    scanf("%d %d %d", &s4->birthday->year, &s4->birthday->month, &s4->birthday->day);

    struct student *head = s1;
    s1->next = s2;
    s2->next = s3;
    s3->next = s4;
    s4->next = NULL;

    double total = 0.0;
    struct student *best = head;
    int idx = 1;

    for (struct student *p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               idx,
               p->number,
               p->name,
               p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);
        total += p->grade;
        if (p->grade > best->grade) {
            best = p;
        }
        idx++;
    }

    double average = total / 4.0;
    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best->name);

    struct student *p = head;
    while (p != NULL) {
        struct student *next = p->next;
        free(p->birthday);
        free(p);
        p = next;
    }

    return 0;
}