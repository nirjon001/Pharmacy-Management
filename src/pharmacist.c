#include "pharmacist.h"
#include "file_handling.h"
#include "drug.h"

int pharmacist_login() {
    FILE *fp;
    char stored_username[MAX_USERNAME], stored_password[MAX_PASSWORD];
    char entered_username[MAX_USERNAME], entered_password[MAX_PASSWORD];
    
    if (open_file_for_reading(&fp, LOGIN_FILE) != SUCCESS) {
        printf(COLOR_RED "Login system error. Contact administrator.\n" COLOR_RESET);
        return FAILURE;
    }
    
    fscanf(fp, "%s %s", stored_username, stored_password);
    fclose(fp);
    
    printf(COLOR_CYAN "\n========== PHARMACIST LOGIN ==========\n" COLOR_RESET);
    printf("Username: ");
    scanf("%s", entered_username);
    printf("Password: ");
    scanf("%s", entered_password);
    
    if (strcmp(stored_username, entered_username) == 0 && 
        strcmp(stored_password, entered_password) == 0) {
        printf(COLOR_GREEN "\nLogin Successful!\n" COLOR_RESET);
        wait_for_key();
        return SUCCESS;
    }
    
    printf(COLOR_RED "\nLogin Failed! Invalid credentials.\n" COLOR_RESET);
    wait_for_key();
    return FAILURE;
}

void add_drug() {
    FILE *fp;
    drug new_drug;
    char continue_choice;
    
    do {
        clear_screen();
        printf(COLOR_CYAN "\n========== ADD NEW DRUG ==========\n" COLOR_RESET);
        
        printf("Drug Name: ");
        scanf("%s", new_drug.name);
        
        printf("Drug ID: ");
        scanf("%d", &new_drug.id);
        while (!validate_drug_id(new_drug.id)) {
            printf(COLOR_RED "Invalid ID! Enter positive number: " COLOR_RESET);
            scanf("%d", &new_drug.id);
        }
        
        printf("Manufacturing Date (DD MM YYYY): ");
        scanf("%d %d %d", &new_drug.mfg.day, &new_drug.mfg.month, &new_drug.mfg.year);
        while (!validate_date(new_drug.mfg)) {
            printf(COLOR_RED "Invalid date! Enter again (DD MM YYYY): " COLOR_RESET);
            scanf("%d %d %d", &new_drug.mfg.day, &new_drug.mfg.month, &new_drug.mfg.year);
        }
        
        printf("Expiry Date (DD MM YYYY): ");
        scanf("%d %d %d", &new_drug.expiry.day, &new_drug.expiry.month, &new_drug.expiry.year);
        while (!validate_date(new_drug.expiry)) {
            printf(COLOR_RED "Invalid date! Enter again (DD MM YYYY): " COLOR_RESET);
            scanf("%d %d %d", &new_drug.expiry.day, &new_drug.expiry.month, &new_drug.expiry.year);
        }
        
        printf("Price (TK): ");
        scanf("%d", &new_drug.price);
        while (!validate_price(new_drug.price)) {
            printf(COLOR_RED "Invalid price! Enter positive number: " COLOR_RESET);
            scanf("%d", &new_drug.price);
        }
        
        printf("Stock Quantity: ");
        scanf("%d", &new_drug.stock);
        while (!validate_stock(new_drug.stock)) {
            printf(COLOR_RED "Invalid stock! Enter non-negative number: " COLOR_RESET);
            scanf("%d", &new_drug.stock);
        }
        
        if (open_file_for_appending(&fp, MEDICINE_FILE) == SUCCESS) {
            write_drug_to_file(fp, &new_drug);
            fclose(fp);
            printf(COLOR_GREEN "\nDrug added successfully!\n" COLOR_RESET);
        }
        
        printf("\nAdd another drug? (Y/N): ");
        scanf(" %c", &continue_choice);
        
    } while (continue_choice == 'Y' || continue_choice == 'y');
    
    wait_for_key();
}

void delete_drug() {
    FILE *original, *temp, *inventory_fp;
    drug d;
    int id, found = 0, count = 0;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== DELETE DRUG ==========\n" COLOR_RESET);
    
    if (open_file_for_reading(&inventory_fp, MEDICINE_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nNo drugs available to delete!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    display_drug_header();
    while (read_drug_from_file(inventory_fp, &d) != EOF) {
        count++;
        display_drug(&d, count);
    }
    fclose(inventory_fp);
    
    if (count == 0) {
        printf(COLOR_YELLOW "\nNo drugs available to delete!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    printf("\nEnter Drug ID to delete: ");
    scanf("%d", &id);
    
    if (open_file_for_reading(&original, MEDICINE_FILE) != SUCCESS) {
        return;
    }
    
    if (open_file_for_writing(&temp, "data/temp.txt") != SUCCESS) {
        fclose(original);
        return;
    }
    
    while (read_drug_from_file(original, &d) != EOF) {
        if (d.id == id) {
            found = 1;
            printf(COLOR_GREEN "\nDrug '%s' (ID: %d) deleted successfully!\n" COLOR_RESET, d.name, d.id);
        } else {
            write_drug_to_file(temp, &d);
        }
    }
    
    fclose(original);
    fclose(temp);
    
    if (found) {
        remove(MEDICINE_FILE);
        rename("data/temp.txt", MEDICINE_FILE);
    } else {
        remove("data/temp.txt");
        printf(COLOR_RED "\nDrug with ID %d not found!\n" COLOR_RESET, id);
    }
    
    wait_for_key();
}

void update_drug() {
    FILE *original, *temp;
    drug d;
    int id, found = 0, choice;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== UPDATE DRUG ==========\n" COLOR_RESET);
    printf("Enter Drug ID to update: ");
    scanf("%d", &id);
    
    if (open_file_for_reading(&original, MEDICINE_FILE) != SUCCESS) {
        return;
    }
    
    if (open_file_for_writing(&temp, "data/temp.txt") != SUCCESS) {
        fclose(original);
        return;
    }
    
    while (read_drug_from_file(original, &d) != EOF) {
        if (d.id == id) {
            found = 1;
            printf(COLOR_GREEN "\nFound Drug:\n" COLOR_RESET);
            display_drug_details(&d);
            
            printf("\nWhat would you like to update?\n");
            printf("1. Name\n2. ID\n3. Manufacturing Date\n4. Expiry Date\n5. Price\n6. Stock\n");
            printf("Enter choice: ");
            choice = get_validated_choice(1, 6);
            
            printf("\nEnter new value:\n");
            switch(choice) {
                case 1: scanf("%s", d.name); break;
                case 2: scanf("%d", &d.id); break;
                case 3: scanf("%d %d %d", &d.mfg.day, &d.mfg.month, &d.mfg.year); break;
                case 4: scanf("%d %d %d", &d.expiry.day, &d.expiry.month, &d.expiry.year); break;
                case 5: scanf("%d", &d.price); break;
                case 6: scanf("%d", &d.stock); break;
            }
            
            printf(COLOR_GREEN "\nDrug updated successfully!\n" COLOR_RESET);
        }
        write_drug_to_file(temp, &d);
    }
    
    fclose(original);
    fclose(temp);
    
    if (found) {
        remove(MEDICINE_FILE);
        rename("data/temp.txt", MEDICINE_FILE);
    } else {
        remove("data/temp.txt");
        printf(COLOR_RED "\nDrug with ID %d not found!\n" COLOR_RESET, id);
    }
    
    wait_for_key();
}

void view_inventory() {
    FILE *fp;
    drug d;
    int count = 0;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== INVENTORY LIST ==========\n" COLOR_RESET);
    
    if (open_file_for_reading(&fp, MEDICINE_FILE) != SUCCESS) {
        printf(COLOR_YELLOW "\nInventory is empty!\n" COLOR_RESET);
        wait_for_key();
        return;
    }
    
    display_drug_header();
    
    while (read_drug_from_file(fp, &d) != EOF) {
        count++;
        display_drug(&d, count);
    }
    
    fclose(fp);
    
    if (count == 0) {
        printf(COLOR_YELLOW "\nNo drugs in inventory!\n" COLOR_RESET);
    } else {
        printf("\n" COLOR_GREEN "Total Drugs: %d\n" COLOR_RESET, count);
    }
    
    wait_for_key();
}

void search_drug() {
    int id, found;
    drug d;
    
    clear_screen();
    printf(COLOR_CYAN "\n========== SEARCH DRUG ==========\n" COLOR_RESET);
    printf("Enter Drug ID to search: ");
    scanf("%d", &id);
    
    found = search_drug_in_file(id, NULL, &d);
    
    if (found) {
        display_drug_details(&d);
    } else {
        printf(COLOR_RED "\nDrug with ID %d not found!\n" COLOR_RESET, id);
    }
    
    wait_for_key();
}

void pharmacist_menu() {
    int choice;
    
    do {
        clear_screen();
        printf(BOLD_PURPLE "\n========== PHARMACIST DASHBOARD ==========\n" COLOR_RESET);
        printf("1. Add Drug\n");
        printf("2. Delete Drug\n");
        printf("3. Update Drug\n");
        printf("4. View Inventory\n");
        printf("5. Search Drug\n");
        printf("6. Logout\n");
        printf("\nEnter your choice: ");
        
        choice = get_validated_choice(1, 6);
        
        switch(choice) {
            case 1: add_drug(); break;
            case 2: delete_drug(); break;
            case 3: update_drug(); break;
            case 4: view_inventory(); break;
            case 5: search_drug(); break;
            case 6: printf(COLOR_GREEN "\nLogging out...\n" COLOR_RESET); break;
        }
    } while (choice != 6);
}