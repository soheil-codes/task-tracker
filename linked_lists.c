#include "linked_lists.h"

// ---------------- BOARD FUNCTIONS ----------------

Board* load_boards() {
    FILE *f = fopen("boards.csv", "r");
    if (!f) return NULL;
    
    Board *head = NULL, *tail = NULL;
    char buffer[MAXC];
    
    while (fgets(buffer, MAXC, f)) {
        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strlen(buffer) == 0) continue;
        
        Board *newNode = (Board*)malloc(sizeof(Board));
        newNode->name = strdup(buffer);
        newNode->lists_head = NULL;
        newNode->next = NULL;
        
        if (!head) head = newNode;
        else tail->next = newNode;
        tail = newNode;
    }
    fclose(f);
    return head;
}

void save_boards(Board *head) {
    FILE *f = fopen("boards.csv", "w");
    Board *curr = head;
    while(curr) {
        fprintf(f, "%s\n", curr->name);
        curr = curr->next;
    }
    fclose(f);
}

void add_board(char *name, Board **head) {
    Board *newNode = (Board*)malloc(sizeof(Board));
    newNode->name = strdup(name);
    newNode->lists_head = NULL;
    newNode->next = *head;
    *head = newNode;
    save_boards(*head);
    
    // Create file for lists of this board
    char filename[300];
    sprintf(filename, "%s.csv", name);
    FILE *f = fopen(filename, "w");
    fclose(f);
}

void delete_board(char *name, Board **head) {
    Board *curr = *head, *prev = NULL;
    while(curr) {
        if (strcmp(curr->name, name) == 0) {
            if (prev) prev->next = curr->next;
            else *head = curr->next;
            
            free_lists(curr);
            free(curr->name);
            free(curr);
            
            save_boards(*head);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void free_boards(Board **head) {
    Board *curr = *head;
    while(curr) {
        Board *next = curr->next;
        free_lists(curr);
        free(curr->name);
        free(curr);
        curr = next;
    }
    *head = NULL;
}

// ---------------- LIST FUNCTIONS ----------------

void load_lists(Board *board) {
    if (board->lists_head) return;
    
    char filename[300];
    sprintf(filename, "%s.csv", board->name);
    FILE *f = fopen(filename, "r");
    if (!f) return;
    
    List *head = NULL, *tail = NULL;
    char buffer[MAXC];
    
    while (fgets(buffer, MAXC, f)) {
        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strlen(buffer) == 0) continue;
        
        List *newNode = (List*)malloc(sizeof(List));
        newNode->name = strdup(buffer);
        newNode->tasks_head = NULL;
        newNode->next = NULL;
        
        if (!head) head = newNode;
        else tail->next = newNode;
        tail = newNode;
    }
    fclose(f);
    board->lists_head = head;
}

void save_lists(Board *board) {
    char filename[300];
    sprintf(filename, "%s.csv", board->name);
    FILE *f = fopen(filename, "w");
    
    List *curr = board->lists_head;
    while(curr) {
        fprintf(f, "%s\n", curr->name);
        curr = curr->next;
    }
    fclose(f);
}

void add_list(char *name, Board *board) {
    List *newNode = (List*)malloc(sizeof(List));
    newNode->name = strdup(name);
    newNode->tasks_head = NULL;
    newNode->next = board->lists_head;
    board->lists_head = newNode;
    save_lists(board);
    
    // Create file for tasks of this list
    char filename[400];
    sprintf(filename, "%s_%s.csv", board->name, name);
    FILE *f = fopen(filename, "w");
    fclose(f);
}

void delete_list(char *name, Board *board) {
    List *curr = board->lists_head, *prev = NULL;
    while(curr) {
        if (strcmp(curr->name, name) == 0) {
            if (prev) prev->next = curr->next;
            else board->lists_head = curr->next;
            
            free_tasks(curr);
            free(curr->name);
            free(curr);
            save_lists(board);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void free_lists(Board *board) {
    List *curr = board->lists_head;
    while(curr) {
        List *next = curr->next;
        free_tasks(curr);
        free(curr->name);
        free(curr);
        curr = next;
    }
    board->lists_head = NULL;
}

// ---------------- TASK FUNCTIONS ----------------

void load_tasks(Board *board, List *list) {
    if (list->tasks_head) return; // Already loaded
    
    char filename[400];
    sprintf(filename, "%s_%s.csv", board->name, list->name);
    FILE *f = fopen(filename, "r");
    if (!f) return;
    
    Task *head = NULL, *tail = NULL;
    char buffer[MAXC];
    
    while (fgets(buffer, MAXC, f)) {
        buffer[strcspn(buffer, "\r\n")] = 0;
        if (strlen(buffer) == 0) continue;
        
        Task *newNode = (Task*)malloc(sizeof(Task));
        newNode->name = strdup(buffer);
        newNode->next = NULL;
        
        fgets(buffer, MAXC, f);
        sscanf(buffer, "%d/%d/%d,%d", &newNode->date[0], &newNode->date[1], &newNode->date[2], &newNode->priority);
        
        if (!head) head = newNode;
        else tail->next = newNode;
        tail = newNode;
    }
    fclose(f);
    list->tasks_head = head;
}

void save_tasks(Board *board, List *list) {
    char filename[400];
    sprintf(filename, "%s_%s.csv", board->name, list->name);
    FILE *f = fopen(filename, "w");
    
    Task *curr = list->tasks_head;
    while(curr) {
        fprintf(f, "%s\n", curr->name);
        fprintf(f, "%d/%d/%d,%d\n", curr->date[0], curr->date[1], curr->date[2], curr->priority);
        curr = curr->next;
    }
    fclose(f);
}

void add_task_ui(Board *board, List *list) {
    printf("Enter Task name: ");
    char *name = create_name();
    
    printf("Enter Deadline (DD MM YYYY): ");
    int d, m, y;
    get_date_input(&d, &m, &y);
    
    printf("Enter Priority (1-10): ");
    int p = get_int_input();
    
    Task *newNode = (Task*)malloc(sizeof(Task));
    newNode->name = name;
    newNode->date[0] = d; newNode->date[1] = m; newNode->date[2] = y;
    newNode->priority = p;
    newNode->next = list->tasks_head;
    list->tasks_head = newNode;
    
    save_tasks(board, list);
    printf("Task added successfully!\n");
}

void edit_task_ui(Board *board, List *list) {
    printf("Enter name of task to edit: ");
    char *name = create_name();
    
    Task *curr = list->tasks_head;
    while(curr) {
        if (strcmp(curr->name, name) == 0) {
            printf("Enter new name (or press Enter to keep): ");
            char *new_name = create_name();
            if (strlen(new_name) > 0) {
                free(curr->name);
                curr->name = new_name;
            } else free(new_name);
            
            printf("Enter new Deadline (DD MM YYYY): ");
            curr->date[0] = get_int_input();
            curr->date[1] = get_int_input();
            curr->date[2] = get_int_input();
            
            printf("Enter new Priority (1-10): ");
            curr->priority = get_int_input();
            
            save_tasks(board, list);
            printf("Task updated!\n");
            return;
        }
        curr = curr->next;
    }
    printf("Task not found.\n");
}

void delete_task_ui(Board *board, List *list) {
    printf("Enter name of task to delete: ");
    char *name = create_name();
    
    Task *curr = list->tasks_head, *prev = NULL;
    while(curr) {
        if (strcmp(curr->name, name) == 0) {
            if (prev) prev->next = curr->next;
            else list->tasks_head = curr->next;
            
            free(curr->name);
            free(curr);
            save_tasks(board, list);
            printf("Task deleted!\n");
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Task not found.\n");
}

void move_task_ui(Board *board, List *list) {
    printf("Enter name of task to move: ");
    char *task_name = create_name();
    printf("Enter destination list name: ");
    char *dest_name = create_name();
    
    Task *curr = list->tasks_head, *prev = NULL;
    while(curr) {
        if (strcmp(curr->name, task_name) == 0) {
            if (prev) prev->next = curr->next;
            else list->tasks_head = curr->next;
            
            // Find dest list
            List *dest = board->lists_head;
            while(dest) {
                if (strcmp(dest->name, dest_name) == 0) {
                    curr->next = dest->tasks_head;
                    dest->tasks_head = curr;
                    save_tasks(board, list);
                    save_tasks(board, dest);
                    printf("Task moved successfully!\n");
                    return;
                }
                dest = dest->next;
            }
            printf("Destination list not found.\n");
            // Revert
            curr->next = list->tasks_head;
            list->tasks_head = curr;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    printf("Task not found.\n");
}

void free_tasks(List *list) {
    Task *curr = list->tasks_head;
    while(curr) {
        Task *next = curr->next;
        free(curr->name);
        free(curr);
        curr = next;
    }
    list->tasks_head = NULL;
}

// ---------------- BONUS (SORTING) ----------------

void sort_tasks_by_priority(List *list) {
    if (!list->tasks_head || !list->tasks_head->next) return;
    Task *sorted = NULL;
    Task *curr = list->tasks_head;
    while(curr) {
        Task *next = curr->next;
        if (!sorted || curr->priority > sorted->priority) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Task *tmp = sorted;
            while(tmp->next && curr->priority <= tmp->next->priority) {
                tmp = tmp->next;
            }
            curr->next = tmp->next;
            tmp->next = curr;
        }
        curr = next;
    }
    list->tasks_head = sorted;
}

void sort_tasks_by_deadline(List *list) {
    if (!list->tasks_head || !list->tasks_head->next) return;
    Task *sorted = NULL;
    Task *curr = list->tasks_head;
    while(curr) {
        Task *next = curr->next;
        if (!sorted || compare_dates(curr->date, sorted->date) < 0) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Task *tmp = sorted;
            while(tmp->next && compare_dates(curr->date, tmp->next->date) >= 0) {
                tmp = tmp->next;
            }
            curr->next = tmp->next;
            tmp->next = curr;
        }
        curr = next;
    }
    list->tasks_head = sorted;
}