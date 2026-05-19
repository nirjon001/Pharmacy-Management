#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "common.h"

// Customer functions
void customer_menu();
void display_customer_menu();

// Cart functions
void add_to_cart();
void remove_from_cart();
void clear_cart();
void view_cart();
void checkout();
void generate_bill(int total);

#endif