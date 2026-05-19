#include "../headers/drug.h"

int validate_drug_id(int id) {
    return id > 0;
}

int validate_price(int price) {
    return price > 0;
}

int validate_stock(int stock) {
    return stock >= 0;
}

int validate_date(date d) {
    if (d.year < 2000 || d.year > 2100) return 0;
    if (d.month < 1 || d.month > 12) return 0;
    if (d.day < 1 || d.day > 31) return 0;
    
    // Simple month-day validation
    if ((d.month == 4 || d.month == 6 || d.month == 9 || d.month == 11) && d.day > 30) return 0;
    if (d.month == 2) {
        int isLeap = (d.year % 4 == 0 && (d.year % 100 != 0 || d.year % 400 == 0));
        if (d.day > (isLeap ? 29 : 28)) return 0;
    }
    return 1;
}

void display_drug_header() {
    printf(COLOR_CYAN "\n%-4s %-20s %-8s %-12s %-12s %-10s %-10s\n" COLOR_RESET, 
           "No.", "Drug Name", "ID", "MFG Date", "EXP Date", "Price", "Stock");
    printf("-------------------------------------------------------------------------------------\n");
}

void display_drug(const drug *d, int serial) {
    printf("%-4d %-20s %-8d %02d/%02d/%-4d %02d/%02d/%-4d %10d %10d\n",
           serial, d->name, d->id,
           d->mfg.day, d->mfg.month, d->mfg.year,
           d->expiry.day, d->expiry.month, d->expiry.year,
           d->price, d->stock);
}

void display_drug_details(const drug *d) {
    printf(COLOR_GREEN "\n========== DRUG DETAILS ==========\n" COLOR_RESET);
    printf("Name: %s\n", d->name);
    printf("ID: %d\n", d->id);
    printf("Manufacturing Date: %02d/%02d/%04d\n", d->mfg.day, d->mfg.month, d->mfg.year);
    printf("Expiry Date: %02d/%02d/%04d\n", d->expiry.day, d->expiry.month, d->expiry.year);
    printf("Price: %d TK\n", d->price);
    printf("Stock Available: %d\n", d->stock);
    printf(COLOR_GREEN "==================================\n" COLOR_RESET);
}

void copy_drug(drug *dest, const drug *src) {
    strcpy(dest->name, src->name);
    dest->id = src->id;
    dest->mfg = src->mfg;
    dest->expiry = src->expiry;
    dest->price = src->price;
    dest->stock = src->stock;
}