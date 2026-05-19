#include "customer.h"
#include "pharmacist.h"
#include "file_handling.h"
#include "drug.h"

void display_customer_menu() {
    printf(BOLD_PURPLE "\n========== CUSTOMER DASHBOARD ==========\n" COLOR_RESET);
    printf("1. View Inventory\n");
    printf("2. Add to Cart\n");
    printf("3. Remove from Cart\n");
    printf("4. View Cart\n");
    printf("5. Checkout\n");
    printf("6. Clear Cart\n");
    printf("7. Logout\n");
    printf("\nEnter your choice: ");
}

void customer_menu() {
    int choice;
    
    do {
        clear_screen();
        printf(COLOR_GREEN "\n      ****** Welcome Customer ******\n" COLOR_RESET);
        display_customer_menu();
        
        choice = get_validated_choice(1, 7);
        
        switch(choice) {
            case 1: view_inventory(); break;
            case 2: add_to_cart(); break;
            case 3: remove_from_cart(); break;
            case 4: view_cart(); break;
            case 5: checkout(); break;
            case 6: clear_cart(); break;
            case 7: printf(COLOR_GREEN "\nThank you for visiting!\n" COLOR_RESET); break;
        }
    } while (choice != 7);
}