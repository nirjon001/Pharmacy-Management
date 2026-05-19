#include "customer.h"
#include "file_handling.h"
#include "drug.h"

void add_to_cart() {
    FILE *cart_fp, *med_fp;
    drug item, med_item;
    char continue_choice;
    int count = 0;
    
    do {
        clear_screen();
        printf(COLOR_CYAN "\n========== AVAILABLE DRUGS ==========\n" COLOR_RESET);
        
        // Display available drugs
        if (open_file_for_reading(&med_fp, MEDICINE_FILE) != SUCCESS) {
            printf(COLOR_YELLOW "\nNo drugs available!\n" COLOR_RESET);
            wait_for_key();
            return;
        }
        
        display_drug_header();
        count = 0;
        while (read_drug_from_file(med_fp, &med_item) != EOF) {
            count++;
            display_drug(&med_item, count);
        }
        fclose(med_fp);
        
        printf(COLOR_CYAN "\n========== ADD TO CART ==========\n" COLOR_RESET);
        
        printf("Enter Drug ID: ");
        scanf("%d", &item.id);

        if (!search_drug_in_file(item.id, NULL, &item)) {
            printf(COLOR_RED "\nDrug with ID %d not found in inventory!\n" COLOR_RESET, item.id);
            printf("\nTry another ID? (Y/N): ");
            scanf(" %c", &continue_choice);
            continue;
        }
        
        if (open_file_for_appending(&cart_fp, CART_FILE) == SUCCESS) {
            write_cart_to_file(cart_fp, &item);
            fclose(cart_fp);
            printf(COLOR_GREEN "\nItem added to cart!\n" COLOR_RESET);
        }
        
        printf("\nAdd another item? (Y/N): ");
        scanf(" %c", &continue_choice);
        
    } while (continue_choice == 'Y' || continue_choice == 'y');
}

void remove_from_cart() {
    FILE *original, *temp, *cart_fp;
    drug item;
    int id, found = 0, count = 0, total = 0;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== YOUR CART ==========\n" COLOR_RESET);
    
    // Display current cart
    if (open_file_for_reading(&cart_fp, CART_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("\n%-4s %-20s %-8s %-10s\n", "No.", "Drug Name", "ID", "Price (TK)");
    printf("----------------------------------------\n");
    
    while (read_cart_from_file(cart_fp, &item) != EOF) {
        count++;
        total += item.price;
        printf("%-4d %-20s %-8d %-10d\n", count, item.name, item.id, item.price);
    }
    fclose(cart_fp);
    
    if (count == 0) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("----------------------------------------\n");
    printf(COLOR_GREEN "Total Items: %d | Total Amount: %d TK\n" COLOR_RESET, count, total);
    
    printf(COLOR_CYAN "\n========== REMOVE FROM CART ==========\n" COLOR_RESET);
    printf("Enter Drug ID to remove: ");
    scanf("%d", &id);
    
    if (open_file_for_reading(&original, CART_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    if (open_file_for_writing(&temp, "data/cart_temp.txt") != SUCCESS) {
        fclose(original);
        return;
    }
    
    while (read_cart_from_file(original, &item) != EOF) {
        if (item.id == id) {
            found = 1;
            printf(COLOR_GREEN "\nItem '%s' removed from cart!\n" COLOR_RESET, item.name);
        } else {
            write_cart_to_file(temp, &item);
        }
    }
    
    fclose(original);
    fclose(temp);
    
    if (found) {
        remove(CART_FILE);
        rename("data/cart_temp.txt", CART_FILE);
    } else {
        remove("data/cart_temp.txt");
        printf(COLOR_RED "\nItem with ID %d not found in cart!\n" COLOR_RESET, id);
    }
    
    wait_for_key();
}

void clear_cart() {
    FILE *fp;
    
    if (open_file_for_writing(&fp, CART_FILE) == SUCCESS) {
        fclose(fp);
        printf(COLOR_GREEN "\nCart cleared successfully!\n" COLOR_RESET);
    }
    
    wait_for_key();
}

void view_cart() {
    FILE *fp;
    drug item;
    int count = 0, total = 0;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== YOUR CART ==========\n" COLOR_RESET);
    
    if (open_file_for_reading(&fp, CART_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("\n%-4s %-20s %-8s %-10s\n", "No.", "Drug Name", "ID", "Price (TK)");
    printf("----------------------------------------\n");
    
    while (read_cart_from_file(fp, &item) != EOF) {
        count++;
        total += item.price;
        printf("%-4d %-20s %-8d %-10d\n", count, item.name, item.id, item.price);
    }
    
    fclose(fp);
    
    if (count == 0) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
    } else {
        printf("----------------------------------------\n");
        printf(COLOR_GREEN "Total Items: %d | Total Amount: %d TK\n" COLOR_RESET, count, total);
    }
    
    wait_for_key();
}

void generate_bill(int total) {
    printf(COLOR_CYAN "\n========== BILL SUMMARY ==========\n" COLOR_RESET);
    printf("Total Amount Payable: %d TK\n", total);
    printf(COLOR_GREEN "\nPlease pay at the counter.\n" COLOR_RESET);
    printf("===================================\n");
}

void checkout() {
    FILE *fp;
    drug item;
    int total = 0, count = 0;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== CHECKOUT ==========\n" COLOR_RESET);
    
    if (open_file_for_reading(&fp, CART_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nCart is empty! Add items before checkout.\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("\n%-4s %-20s %-10s\n", "No.", "Drug Name", "Price (TK)");
    printf("--------------------------------\n");
    
    while (read_cart_from_file(fp, &item) != EOF) {
        count++;
        total += item.price;
        printf("%-4d %-20s %-10d\n", count, item.name, item.price);
    }
    
    fclose(fp);
    
    if (count == 0) {
        printf(COLOR_YELLOW "\nCart is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("--------------------------------\n");
    printf(COLOR_GREEN "Total: %d TK\n" COLOR_RESET, total);
    generate_bill(total);
    
    // Clear cart after successful checkout
    clear_cart();
    
    printf(COLOR_GREEN "\nThank you for shopping with us!\n" COLOR_RESET);
    wait_for_key();
}