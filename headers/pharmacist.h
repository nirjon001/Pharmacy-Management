#ifndef PHARMACIST_H
#define PHARMACIST_H

#include "common.h"

// Pharmacist authentication
int pharmacist_login();
void pharmacist_menu();

// Drug management functions
void add_drug();
void delete_drug();
void update_drug();
void view_inventory();
void search_drug();

#endif