#include "main_funcs.h"
#include "linked_lists.h"

int main() {
    printf("\tWelcome to your UT-Board Todo program\n");
    
    int today[3] = {0};
    int logged_in = 0;
    char current_user[100] = "";

    while (1) {
        if (!logged_in) {
            int choice = main_menu();
            if (choice == 1) sign_up();
            else if (choice == 2) {
                if (login()) {
                    logged_in = 1;
                    printf("Enter today's date (DD MM YYYY): ");
                    get_date_input(&today[0], &today[1], &today[2]);
                    show_reminders(today);
                }
            }
            else if (choice == 0) break;
            else printf("Invalid input!\n");
        } 
        else {
            // Logged in - Board Menu
            int choice = board_menu();
            Board *boards = load_boards();
            
            if (choice == 1) { // View Boards
                if (!boards) {
                    printf("No boards found. Create one first.\n");
                    continue;
                }
                printf("\n--- Your Boards ---\n");
                Board *curr = boards;
                while(curr) {
                    printf("- %s\n", curr->name);
                    curr = curr->next;
                }
                printf("-------------------\n");
                printf("Enter board name to open (or 0 to go back): ");
                char *b_name = create_name();
                if (strcmp(b_name, "0") != 0) {
                    Board *selected = boards;
                    while(selected) {
                        if (strcmp(selected->name, b_name) == 0) break;
                        selected = selected->next;
                    }
                    if (selected) {
                        load_lists(selected);
                        // Lists Menu Loop
                        while(1) {
                            int l_choice = lists_menu();
                            if (l_choice == 0) break;
                            
                            if (l_choice == 1) { // View Lists
                                printf("\nLists in %s:\n", selected->name);
                                List *l_curr = selected->lists_head;
                                while(l_curr) {
                                    printf("- %s\n", l_curr->name);
                                    l_curr = l_curr->next;
                                }
                                printf("Enter list name to open (or 0 to go back): ");
                                char *l_name = create_name();
                                if (strcmp(l_name, "0") != 0) {
                                    List *sel_list = selected->lists_head;
                                    while(sel_list) {
                                        if (strcmp(sel_list->name, l_name) == 0) break;
                                        sel_list = sel_list->next;
                                    }
                                    if (sel_list) {
                                        load_tasks(selected, sel_list);
                                        // Tasks Menu Loop
                                        while(1) {
                                            printf("\nTasks in %s > %s:\n", selected->name, sel_list->name);
                                            Task *t_curr = sel_list->tasks_head;
                                            while(t_curr) {
                                                printf("  * %s (Due: %d/%d/%d, Priority: %d)\n", t_curr->name, t_curr->date[0], t_curr->date[1], t_curr->date[2], t_curr->priority);
                                                t_curr = t_curr->next;
                                            }
                                            
                                            int t_choice = tasks_menu();
                                            if (t_choice == 0) break;
                                            else if (t_choice == 2) add_task_ui(selected, sel_list);
                                            else if (t_choice == 3) edit_task_ui(selected, sel_list);
                                            else if (t_choice == 4) delete_task_ui(selected, sel_list);
                                            else if (t_choice == 5) move_task_ui(selected, sel_list);
                                            else if (t_choice == 6) {
                                                sort_tasks_by_priority(sel_list);
                                                save_tasks(selected, sel_list);
                                                printf("Sorted by Priority!\n");
                                            }
                                            else if (t_choice == 7) {
                                                sort_tasks_by_deadline(sel_list);
                                                save_tasks(selected, sel_list);
                                                printf("Sorted by Deadline!\n");
                                            }
                                        }
                                    } else printf("List not found.\n");
                                }
                            } 
                            else if (l_choice == 2) { // Create List
                                printf("Enter new list name: ");
                                char *l_name = create_name();
                                add_list(l_name, selected);
                                free(l_name);
                            }
                            else if (l_choice == 3) { // Delete List
                                printf("Enter list name to delete: ");
                                char *l_name = create_name();
                                delete_list(l_name, selected);
                                free(l_name);
                            }
                        }
                    } else printf("Board not found.\n");
                }
                free(b_name);
            } 
            else if (choice == 2) { // Create Board
                printf("Enter new board name: ");
                char *b_name = create_name();
                add_board(b_name, &boards);
                free(b_name);
            }
            else if (choice == 3) { // Delete Board
                printf("Enter board name to delete: ");
                char *b_name = create_name();
                delete_board(b_name, &boards);
                free(b_name);
            }
            else if (choice == 0) { // Logout
                chdir("..");
                logged_in = 0;
                printf("Logged out successfully.\n");
            }
            
            free_boards(&boards);
        }
    }
    return 0;
}