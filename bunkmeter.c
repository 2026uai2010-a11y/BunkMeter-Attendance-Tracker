/* BunkMeter - Attendance Tracker and Next Lecture Predictor
   Subject : Data Structures using C (Sem 1)
   Compile : gcc bunkmeter.c -o bunkmeter
   Run     : ./bunkmeter attendance.csv
   Data structures used: struct, linked list, array, stack, queue,
                         array of pointers + bubble sort, linear search */
#define _CRT_SECURE_NO_WARNINGS   /* for Visual Studio */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXL 40          /* max lectures */
#define LIMIT 75.0       /* minimum attendance % */

/* ---------- linked list node (one student) ---------- */
struct Student {
    char roll[20];
    char name[60];
    int att[MAXL];       /* 1 = present, 0 = absent */
    int present;         /* total lectures attended */
    float pct;           /* attendance percentage */
    struct Student *next;
};

struct Student *head = NULL;   /* start of linked list */
int total = 0;                 /* number of lectures */
int count = 0;                 /* number of students */
char dates[MAXL][10];          /* lecture dates */

/* ---------- queue (array) : students to be warned ---------- */
struct Student *queue[100];
int front = 0, rear = -1;

void enqueue(struct Student *s) { rear++; queue[rear] = s; }
struct Student *dequeue() {
    if (front > rear) return NULL;
    front++;
    return queue[front - 1];
}

/* ---------- stack (array) : used to show recent lectures ---------- */
int stack[MAXL];
int top = -1;

void push(int x) { top++; stack[top] = x; }
int pop() { top--; return stack[top + 1]; }

/* ---------- add student at end of linked list ---------- */
void addStudent(struct Student *s) {
    struct Student *t;
    s->next = NULL;
    if (head == NULL) { head = s; return; }
    t = head;
    while (t->next != NULL) t = t->next;
    t->next = s;
}

/* ---------- read csv file ---------- */
void loadFile(const char *fname) {
    FILE *fp = fopen(fname, "r");
    char line[500], *p;
    int i;
    struct Student *s;
    if (fp == NULL) { printf("File not found!\n"); exit(0); }

    fgets(line, 500, fp);                 /* header line */
    p = strtok(line, ",\r\n");            /* roll */
    p = strtok(NULL, ",\r\n");            /* name */
    while ((p = strtok(NULL, ",\r\n")) != NULL) {
        strcpy(dates[total], p);
        total++;
    }

    while (fgets(line, 500, fp) != NULL) {
        if (strlen(line) < 5) continue;   /* skip empty line */
        s = (struct Student *) malloc(sizeof(struct Student));
        strcpy(s->roll, strtok(line, ","));
        strcpy(s->name, strtok(NULL, ","));
        s->present = 0;
        for (i = 0; i < total; i++) {
            s->att[i] = atoi(strtok(NULL, ",\r\n"));
            s->present += s->att[i];
        }
        s->pct = s->present * 100.0 / total;
        addStudent(s);
        count++;
    }
    fclose(fp);
}

/* ---------- 1. show all students ---------- */
void showAll() {
    struct Student *s = head;
    int n = 1;
    printf("\nNo  Roll         Name                       Present  %%\n");
    while (s != NULL) {
        printf("%-3d %-12s %-26s %2d/%d  %.1f\n", n, s->roll, s->name, s->present, total, s->pct);
        s = s->next; n++;
    }
}

/* ---------- 2. search by roll number (linear search) ---------- */
struct Student *search(char *roll) {
    struct Student *s = head;
    while (s != NULL) {
        if (strcmp(s->roll, roll) == 0) return s;
        s = s->next;
    }
    return NULL;
}

/* show one student with last 5 lectures using stack */
void showOne(struct Student *s) {
    int i, k;
    printf("\n%s  %s\n", s->roll, s->name);
    printf("Present %d out of %d  = %.2f%%\n", s->present, total, s->pct);
    if (s->pct < LIMIT) printf("WARNING: below %.0f%%\n", LIMIT);
    else printf("Status: Safe\n");

    for (i = total - 5; i < total; i++) push(i);      /* push last 5 lectures */
    printf("Last 5 lectures (latest first): ");
    for (k = 0; k < 5; k++) {
        i = pop();                                    /* pop gives latest first */
        printf("%s=%s  ", dates[i], s->att[i] ? "P" : "A");
    }
    printf("\n");
}

/* how many more lectures needed to reach 75% */
void needed(struct Student *s) {
    int p = s->present, t = total, extra = 0;
    while (p * 100.0 / t < LIMIT) { p++; t++; extra++; }
    if (extra > 0) printf("Needs to attend next %d lectures in a row to reach %.0f%%\n", extra, LIMIT);
    else {
        int bunk = 0;
        while (p * 100.0 / (t + bunk + 1) >= LIMIT) bunk++;
        printf("Can miss next %d lectures and still stay above %.0f%%\n", bunk, LIMIT);
    }
}

/* ---------- 3. defaulter list using queue ---------- */
void defaulters() {
    struct Student *s = head, *d;
    front = 0; rear = -1;
    while (s != NULL) {
        if (s->pct < LIMIT) enqueue(s);
        s = s->next;
    }
    printf("\nStudents below %.0f%% (%d):\n", LIMIT, rear + 1);
    while ((d = dequeue()) != NULL)
        printf("%-12s %-26s %.1f%%\n", d->roll, d->name, d->pct);
}

/* ---------- 4. ranking using bubble sort ---------- */
void ranking() {
    struct Student *arr[100], *s = head, *tmp;
    int i, j, n = 0;
    while (s != NULL) { arr[n++] = s; s = s->next; }
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (arr[j]->pct < arr[j + 1]->pct) {
                tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
    printf("\nTop 5:\n");
    for (i = 0; i < 5; i++) printf("%d. %-26s %.1f%%\n", i + 1, arr[i]->name, arr[i]->pct);
    printf("\nLowest 5:\n");
    for (i = n - 1; i >= n - 5; i--) printf("%-26s %.1f%%\n", arr[i]->name, arr[i]->pct);
}

/* ---------- 5. class attendance on each date ---------- */
void dateWise() {
    int i, c;
    struct Student *s;
    printf("\nDate     Present  Percent\n");
    for (i = 0; i < total; i++) {
        c = 0;
        for (s = head; s != NULL; s = s->next) c += s->att[i];
        printf("%-8s %-8d %.1f%%\n", dates[i], c, c * 100.0 / count);
    }
}

/* ---------- 6. prediction ----------
   score = 0.4 * (last 3 lectures) + 0.4 * (overall till now) + 0.2 * (last lecture)
   if score >= 0.5 we predict PRESENT, else ABSENT                    */
float score(struct Student *s, int t) {      /* uses only lectures before t */
    int i, last3 = 0, all = 0;
    for (i = t - 3; i < t; i++) last3 += s->att[i];
    for (i = 0; i < t; i++) all += s->att[i];
    return 0.4 * last3 / 3.0 + 0.4 * all / (float) t + 0.2 * s->att[t - 1];
}

void predictOne(struct Student *s) {
    float sc = score(s, total);
    printf("Chance of coming to next lecture: %.0f%%  -> %s\n", sc * 100,
           sc >= 0.5 ? "Will come" : "May be absent");
}

/* test the formula on the last 5 lectures */
void testModel() {
    int t, right = 0, n = 0, base = 0, tp = 0, fp = 0, fn = 0, pred;
    struct Student *s;
    for (t = total - 5; t < total; t++)
        for (s = head; s != NULL; s = s->next) {
            pred = score(s, t) >= 0.5;
            if (pred == s->att[t]) right++;
            if (s->att[t] == 1) base++;           /* "everyone comes" is right here */
            if (!pred && !s->att[t]) tp++;        /* absent predicted correctly */
            if (!pred && s->att[t]) fp++;
            if (pred && !s->att[t]) fn++;
            n++;
        }
    printf("\nTested on last 5 lectures (%d cases)\n", n);
    printf("Our accuracy          : %.1f%%\n", right * 100.0 / n);
    printf("'Everyone comes' guess: %.1f%%\n", base * 100.0 / n);
    printf("Absences caught       : %d out of %d\n", tp, tp + fn);
    printf("Wrong absence alarms  : %d\n", fp);
}

/* ---------- 7. whole class prediction ---------- */
void classPredict() {
    struct Student *s;
    int c = 0;
    for (s = head; s != NULL; s = s->next) if (score(s, total) >= 0.5) c++;
    printf("\nExpected to come next lecture: %d out of %d students\n", c, count);
}

int main(int argc, char *argv[]) {
    int ch;
    char roll[20];
    struct Student *s;

    loadFile(argc > 1 ? argv[1] : "attendance.csv");
    printf("BunkMeter - %d students, %d lectures loaded\n", count, total);

    do {
        printf("\n===== MENU =====\n");
        printf("1. Show all students\n2. Search student by roll no\n3. Students below 75%%\n");
        printf("4. Top 5 and lowest 5\n5. Date wise class attendance\n");
        printf("6. Predict next lecture (one student)\n7. Predict whole class\n");
        printf("8. Test the prediction\n0. Exit\nEnter choice: ");
        scanf("%d", &ch);

        if (ch == 1) showAll();
        else if (ch == 2 || ch == 6) {
            printf("Enter roll no: ");
            scanf("%s", roll);
            s = search(roll);
            if (s == NULL) printf("Student not found\n");
            else if (ch == 2) { showOne(s); needed(s); }
            else { printf("%s\n", s->name); predictOne(s); }
        }
        else if (ch == 3) defaulters();
        else if (ch == 4) ranking();
        else if (ch == 5) dateWise();
        else if (ch == 7) classPredict();
        else if (ch == 8) testModel();
    } while (ch != 0);

    printf("Bye!\n");
    return 0;
}
