#include "common.h"

void clear_screen() {
    system("cls");
}

void wait_for_key() {
    printf("\nPress any key to continue...");
    getch();
    clear_screen();
}

int get_validated_choice(int min, int max) {
    int choice;
    while (1) {
        scanf("%d", &choice);
        if (choice >= min && choice <= max) {
            return choice;
        }
        printf(COLOR_RED "Invalid choice! Please enter %d-%d: " COLOR_RESET, min, max);
    }
}

void display_welcome_banner() {
    printf(COLOR_BLUE "\n\n\t\t**************************************************\n");
    printf(COLOR_BLUE "\t\t*                                                *\n");
    printf(COLOR_BLUE "\t\t*   * * * * * * * * * * * * * * * * * * * * * *  *\n");
    printf(COLOR_BLUE "\t\t*    * * * * * * * * * * * * * * * * * * * * *   *\n");
    printf(COLOR_BLUE "\t\t*          -----------------------------         *\n");
    printf(COLOR_BLUE "\t\t*                  WELCOME                       *\n");
    printf(COLOR_BLUE "\t\t*                    TO                          *\n");
    printf(COLOR_BLUE "\t\t*              BARISAL PHARMACY                  *\n");
    printf(COLOR_BLUE "\t\t*          -----------------------------         *\n");
    printf(COLOR_BLUE "\t\t*    * * * * * * * * * * * * * * * * * * * * *   *\n");
    printf(COLOR_BLUE "\t\t*   * * * * * * * * * * * * * * * * * * * * * *  *\n");
    printf(COLOR_BLUE "\t\t*                                                *\n");
    printf(COLOR_BLUE "\t\t*                                                *\n");
    printf(COLOR_BLUE "\t\t**************************************************\n\n\n");
    printf(COLOR_RESET "All your medicines in one place!!!\n");
}