#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Student {
    int id;
    char name[50];
    int marks[5];
    int total;
    float avg;
};

void calculate(struct Student *s) {
    int *m = s->marks;
    s->total = 0;

    for(int i = 0; i < 5; i++) {
        s->total += *(m + i); 
    }

    s->avg = s->total / 5.0;

    s->total = s->total | 1;  

    if (s->total & 1) {
        printf("Total for %s is odd after bitwise OR\n", s->name);
    }
}

void swap(struct Student *a, struct Student *b) {
    a->total = a->total ^ b->total;
    b->total = a->total ^ b->total;
    a->total = a->total ^ b->total;
}

void sortStudents(struct Student *s, int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            if((s+i)->total < (s+j)->total) {
                struct Student temp = *(s+i);
                *(s+i) = *(s+j);
                *(s+j) = temp;
            }
        }
    }
}

int main() {
    struct Student s[MAX];
    struct Student *ptr = s;
    int n;

    printf("Roll No: 2205460\n");
    printf("Name: Guru Prasad\n\n");

    printf("Enter number of students (<=10): ");
    scanf("%d", &n);

    for(int i = 0; i < n; i++) {
        printf("\nStudent %d\n", i+1);
        printf("Enter ID: ");
        scanf("%d", &(ptr+i)->id);

        printf("Enter Name: ");
        scanf("%s", (ptr+i)->name);

        printf("Enter 5 marks: ");
        for(int j = 0; j < 5; j++) {
            scanf("%d", &((ptr+i)->marks[j]));
        }

        calculate(ptr+i);
    }

    sortStudents(ptr, n);

    FILE *fp = fopen("students.txt", "w");

    if(fp == NULL) {
        printf("File error!\n");
        return 1;
    }

    for(int i = 0; i < n; i++) {
        fprintf(fp, "%d %s %d %.2f\n",
                (ptr+i)->id,
                (ptr+i)->name,
                (ptr+i)->total,
                (ptr+i)->avg);
    }

    fclose(fp);

    fp = fopen("students.txt", "r");

    printf("\n--- Data from File ---\n");

    for(int i = 0; i < n; i++) {
        fscanf(fp, "%d %s %d %f",
               &s[i].id,
               s[i].name,
               &s[i].total,
               &s[i].avg);

        printf("ID: %d Name: %s Total: %d Avg: %.2f\n",
               s[i].id,
               s[i].name,
               s[i].total,
               s[i].avg);
    }

    fclose(fp);

    return 0;
}