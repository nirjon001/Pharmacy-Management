#ifndef DRUG_H
#define DRUG_H

#include "common.h"

// Drug validation functions
int validate_drug_id(int id);
int validate_price(int price);
int validate_stock(int stock);
int validate_date(date d);

// Drug display functions
void display_drug_header();
void display_drug(const drug *d, int serial);
void display_drug_details(const drug *d);

// Drug operations
void copy_drug(drug *dest, const drug *src);

#endif