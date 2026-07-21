#include "main_funcs.h"
#include "linked_lists.h"

char *create_name() {
    char buffer[MAXC];
    if (!fgets(buffer, MAXC, stdin)) return NULL;
    buffer[strcspn(buffer, "\r\n")] = 0; // حذف Enter
    return strdup(buffer);
}

int get_int_input() {
    char buffer[100];
    int val;
    while (1) {
        if (!fgets(buffer, sizeof(buffer), stdin)) return -1;
        if (sscanf(buffer, "%d", &val) == 1) {
            return val;
        }
        printf("Invalid input. Please enter a number: ");
    }
}

void get_date_input(int *d, int *m, int *y) {
    char buffer[100];
    while (1) {
        if (!fgets(buffer, sizeof(buffer), stdin)) continue;
        if (sscanf(buffer, "%d %d %d", d, m, y) == 3) return;
        printf("Invalid format. Please enter date as DD MM YYYY: ");
    }
}

int compare_dates(int d1[3], int d2[3]) {
    if (d1[2] != d2[2]) return (d1[2] > d2[2]) ? 1 : -1;
    if (d1[1] != d2[1]) return (d1[1] > d2[1]) ? 1 : -1;
    if (d1[0] != d2[0]) return (d1[0] > d2[0]) ? 1 : -1;
    return 0;
}

int sign_up() {
    printf("Enter <username> and <password> separated by space:\n");
    char *input = create_name();
    if (!input) return 0;

    char u[100], p[100];
    if (sscanf(input, "%99s %99s", u, p) != 2) {
        printf("Invalid format. Please enter both username and password.\n");
        free(input);
        return 0;
    }
    free(input);

    FILE *Users_file = fopen("user_passwords.csv", "a+");
    if (!Users_file) return 0;
    fprintf(Users_file, "%s,%s\n", u, p);
    fclose(Users_file);

    char dir_name[110];
    sprintf(dir_name, "user_%s", u);
    
    if (MKDIR(dir_name) == 0) {
        printf("Directory created successfully.\n");
    }
    

    if (chdir(dir_name) == 0) {
        FILE *bf = fopen("boards.csv", "w");
        if (bf) fclose(bf);
        chdir("..");
    } else {
        printf("Failed to access user directory.\n");
    }
    
    printf("Sign up successful! Please login.\n");
    return 1;
}

int login() {
    printf("Enter <username> <password> separated by space:\n");
    char *input = create_name();
    if (!input) return 0;

    char u[100], p[100];
    if (sscanf(input, "%99s %99s", u, p) != 2) {
        printf("Invalid format. Please enter both username and password.\n");
        free(input);
        return 0;
    }
    free(input);

    char expected_line[250];
    sprintf(expected_line, "%s,%s", u, p);

    FILE *Users_file = fopen("user_passwords.csv", "r");
    if (!Users_file) {
        printf("No users found. Please sign up first.\n");
        return 0;
    }

    char line[250];
    int found = 0;
    while (fgets(line, sizeof(line), Users_file)) {
        line[strcspn(line, "\r\n")] = 0;
        if (strcmp(line, expected_line) == 0) {
            found = 1;
            break;
        }
    }
    fclose(Users_file);

    if (found) {
        char dir_name[110];
        sprintf(dir_name, "user_%s", u);
        if (chdir(dir_name) == 0) {
            printf("Login successful!\n");
            return 1;
        } else {
            printf("User directory not found. Data might be corrupted.\n");
            return 0;
        }
    } else {
        printf("Invalid username or password.\n");
        return 0;
    }
}

void show_reminders(int today[3]) {
    printf("\n--- Reminders (Tasks due in 3 days) ---\n");
    Board *boards = load_boards();
    Board *curr_b = boards;
    int found = 0;
    
    while(curr_b) {
        load_lists(curr_b);
        List *curr_l = curr_b->lists_head;
        while(curr_l) {
            load_tasks(curr_b, curr_l);
            Task *curr_t = curr_l->tasks_head;
            while(curr_t) {
                int diff = 0;
                int t_total = curr_t->date[2]*365 + curr_t->date[1]*30 + curr_t->date[0];
                int c_total = today[2]*365 + today[1]*30 + today[0];
                diff = t_total - c_total;
                
                if (diff >= 0 && diff <= 3) {
                    printf("- [%s > %s] Task: %s (Due: %d/%d/%d)\n", curr_b->name, curr_l->name, curr_t->name, curr_t->date[0], curr_t->date[1], curr_t->date[2]);
                    found = 1;
                }
                curr_t = curr_t->next;
            }
            curr_l = curr_l->next;
        }
        curr_b = curr_b->next;
    }
    if (!found) printf("No tasks due in the next 3 days.\n");
    printf("---------------------------------------\n");
    free_boards(&boards);
}

// Menus
int main_menu() {
    printf("\n1. Sign up\n2. Login\n0. Exit\n> ");
    return get_int_input();
}

int board_menu() {
    printf("\n--- Board Menu ---\n");
    printf("1. View Boards\n2. Create New Board\n3. Delete Board\n0. Go Back\n> ");
    return get_int_input();
}

int lists_menu() {
    printf("\n--- Lists Menu ---\n");
    printf("1. View Lists\n2. Create New List\n3. Delete List\n0. Go Back\n> ");
    return get_int_input();
}

int tasks_menu() {
    printf("\n--- Tasks Menu ---\n");
    printf("1. View Tasks\n2. Add Task\n3. Edit Task\n4. Delete Task\n5. Move Task to Another List\n6. Sort by Priority\n7. Sort by Deadline\n0. Go Back\n> ");
    return get_int_input();
}