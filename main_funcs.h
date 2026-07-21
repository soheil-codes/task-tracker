#ifndef MAIN_FUNCS_H
#define MAIN_FUNCS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_WIN32) || defined(_MSC_VER)
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#include <unistd.h>
#define MKDIR(path) mkdir(path, 0777)
#endif

#define FEXT ".csv"
#define MAXC 256

typedef struct Task Task;
typedef struct List List;
typedef struct Board Board;

struct Task {
    char *name;
    int date[3]; // [Day, Month, Year]
    int priority;
    Task *next;
};

struct List {
    char *name;
    Task *tasks_head;
    List *next;
};

struct Board {
    char *name;
    List *lists_head;
    Board *next;
};

// Utility Functions
char *create_name();
int get_int_input();
void get_date_input(int *d, int *m, int *y);
int compare_dates(int d1[3], int d2[3]);

// Auth Functions
int sign_up();
int login();
void show_reminders(int today[3]);

// Menu Functions
int main_menu();
int board_menu();
int lists_menu();
int tasks_menu();

#endif