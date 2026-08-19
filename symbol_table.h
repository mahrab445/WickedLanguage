#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdio.h>

#define MAX_SYMBOLS 1000
#define MAX_NAME_LENGTH 100
#define MAX_STRING_LENGTH 256

/* =========================================
            Data Types
========================================= */

typedef enum
{
    TYPE_INT,
    TYPE_FLOAT,
    TYPE_CHAR,
    TYPE_STRING,
    TYPE_BOOL,
    TYPE_ARRAY  

} DataType;

/* =========================================
            Symbol Entry
========================================= */

typedef struct
{
    char name[MAX_NAME_LENGTH];

    DataType type;

    int intValue;

    float floatValue;

    char charValue;

    char stringValue[MAX_STRING_LENGTH];

    int boolValue;

    int arraySize;

    int cols; 

    float *arrayData;

} Symbol;

/* =========================================
            Global Table
========================================= */

extern Symbol symbolTable[MAX_SYMBOLS];

extern int symbolCount;

/* =========================================
            Search
========================================= */

int find_symbol(char *name);

/* =========================================
            Insert
========================================= */

void insert_int(char *name, int value);

void insert_float(char *name, float value);

void insert_char(char *name, char value);

void insert_string(char *name, char *value);

void insert_bool(char *name, int value);

void insert_array(char *name, int size);

void insert_array2d(char *name, int rows, int cols);

/* =========================================
            Update
========================================= */

void update_int(char *name, int value);

void update_float(char *name, float value);

void update_char(char *name, char value);

void update_string(char *name, char *value);

void update_bool(char *name, int value);

void update_array_element(char *name, int array_index, float value);

/* =========================================
            Get
========================================= */

int get_int(char *name);

float get_float(char *name);

char get_char(char *name);

char* get_string(char *name);

int get_bool(char *name);

float get_array_element(char *name, int array_index);

int get_array_cols(char *name);

/* =========================================
        Compound Assignment
========================================= */

void add_assign(char *name, int value);

void sub_assign(char *name, int value);

void mul_assign(char *name, int value);

void div_assign(char *name, int value);

void mod_assign(char *name, int value);

/* =========================================
            Utility
========================================= */

void print_symbol_table(void);

#endif