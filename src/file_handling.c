#include "file_handling.h"
#include "drug.h"
#include "common.h"

int open_file_for_reading(FILE **fp, const char *filename) {
    *fp = fopen(filename, "r");
    if (*fp == NULL) {
        printf(COLOR_RED "Error: Cannot open file %s for reading\n" COLOR_RESET, filename);
        return FILE_ERROR;
    }
    return SUCCESS;
}

int open_file_for_writing(FILE **fp, const char *filename) {
    *fp = fopen(filename, "w");
    if (*fp == NULL) {
        printf(COLOR_RED "Error: Cannot open file %s for writing\n" COLOR_RESET, filename);
        return FILE_ERROR;
    }
    return SUCCESS;
}

int open_file_for_appending(FILE **fp, const char *filename) {
    *fp = fopen(filename, "a");
    if (*fp == NULL) {
        printf(COLOR_RED "Error: Cannot open file %s for appending\n" COLOR_RESET, filename);
        return FILE_ERROR;
    }
    return SUCCESS;
}

int read_drug_from_file(FILE *fp, drug *d) {
    return fscanf(fp, "%s %d %d %d %d %d %d %d %d %d", 
                  d->name, &d->id,
                  &d->mfg.day, &d->mfg.month, &d->mfg.year,
                  &d->expiry.day, &d->expiry.month, &d->expiry.year,
                  &d->price, &d->stock);
}

int write_drug_to_file(FILE *fp, const drug *d) {
    return fprintf(fp, "%s %d %d %d %d %d %d %d %d %d\n", 
                   d->name, d->id,
                   d->mfg.day, d->mfg.month, d->mfg.year,
                   d->expiry.day, d->expiry.month, d->expiry.year,
                   d->price, d->stock);
}

int count_drugs_in_file() {
    FILE *fp;
    drug d;
    int count = 0;
    
    if (open_file_for_reading(&fp, MEDICINE_FILE) != SUCCESS) {
        return 0;
    }
    
    while (read_drug_from_file(fp, &d) != EOF) {
        count++;
    }
    
    fclose(fp);
    return count;
}


int search_drug_in_file(int id, const char *name, drug *found_drug) {
    FILE *fp;
    drug d;
    int found = 0;
    
    if (open_file_for_reading(&fp, MEDICINE_FILE) != SUCCESS) {
        return FAILURE;
    }

    
    while (read_drug_from_file(fp, &d) != EOF) {
        if (d.id == id || (name && strcmp(d.name, name) == 0)) {
            copy_drug(found_drug, &d);
            found = 1;
            break;
        }
    }
    
    fclose(fp);
    return found;
}

int read_cart_from_file(FILE *fp, drug *d) {
    return fscanf(fp, "%s %d %d", d->name, &d->id, &d->price);
}

int write_cart_to_file(FILE *fp, const drug *d) {
    return fprintf(fp, "%s %d %d\n", d->name, d->id, d->price);
}