#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>

// Color Definitions
#define COLOR_RESET "\x1b[0m"
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_BLUE "\x1b[1;94m"
#define COLOR_YELLOW "\x1b[1;93m"
#define BOLD_PURPLE "\x1b[1;95m"
#define COLOR_CYAN "\x1b[1;96m"

// Status Codes
#define SUCCESS 1
#define FAILURE 0
#define FILE_ERROR -1

// Maximum Limits
#define MAX_NAME 50
#define MAX_USERNAME 30
#define MAX_PASSWORD 30
#define MAX_DRUGS 100

// Date Structure
typedef struct {
    int day, month, year;
} date;

// Drug Structure
typedef struct {
    char name[MAX_NAME];
    int id;
    date mfg, expiry;
    int price;
    int stock;
} drug;

// Function to clear screen
void clear_screen();

// Function to display welcome banner
void display_welcome_banner();

// Function to get user choice with validation
int get_validated_choice(int min, int max);

// Function to pause and wait for key press
void wait_for_key();

#endif