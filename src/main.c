#include <ctype.h>  // Add this header for tolower()
#include "common.h"
#include "pharmacist.h"
#include "customer.h"

int main() {
    char user_type;
    
    // Create data directory if it doesn't exist
    system("mkdir data 2>nul");
    
    clear_screen();
    display_welcome_banner();
    
    printf("\nAre you a Pharmacist (P) or Customer (C)? ");
    scanf(" %c", &user_type);
    
    clear_screen();
    
   
    switch (tolower(user_type)) {
        case 'p':
            if (pharmacist_login()) {
                pharmacist_menu();
            }
            break;
        case 'c':
            customer_menu();
            break;
        default:
            printf(COLOR_RED "Invalid choice! Please run the program again.\n" COLOR_RESET);
            wait_for_key();
            break;
    }
    
    printf(COLOR_GREEN "\n\nTHANK YOU for visiting BARISAL PHARMACY!\n" COLOR_RESET);
    printf(COLOR_BLUE "STAY SAFE AND STAY HOME!\n" COLOR_RESET);
    
    return 0;
}