#ifndef LINKED_LISTS_H
#define LINKED_LISTS_H

#include "main_funcs.h"

// Board Functions
Board* load_boards();
void save_boards(Board *head);
void add_board(char *name, Board **head);
void delete_board(char *name, Board **head);
void free_boards(Board **head);

// List Functions
void load_lists(Board *board);
void save_lists(Board *board);
void add_list(char *name, Board *board);
void delete_list(char *name, Board *board);
void free_lists(Board *board);

// Task Functions
void load_tasks(Board *board, List *list);
void save_tasks(Board *board, List *list);
void add_task_ui(Board *board, List *list);
void edit_task_ui(Board *board, List *list);
void delete_task_ui(Board *board, List *list);
void move_task_ui(Board *board, List *list);
void free_tasks(List *list);

// Bonus Functions
void sort_tasks_by_priority(List *list);
void sort_tasks_by_deadline(List *list);

#endif