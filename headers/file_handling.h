#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

#include "common.h"

// File paths
#define MEDICINE_FILE "data/medicine.txt"
#define CART_FILE "data/cart.txt"
#define LOGIN_FILE "data/pharmacylogininfo.txt"

// File operations
int open_file_for_reading(FILE **fp, const char *filename);
int open_file_for_writing(FILE **fp, const char *filename);
int open_file_for_appending(FILE **fp, const char *filename);

// Drug file operations
int read_drug_from_file(FILE *fp, drug *d);
int write_drug_to_file(FILE *fp, const drug *d);
int count_drugs_in_file();
int search_drug_in_file(int id, const char *name, drug *found_drug);

// Cart file operations
int read_cart_from_file(FILE *fp, drug *d);
int write_cart_to_file(FILE *fp, const drug *d);

#endif