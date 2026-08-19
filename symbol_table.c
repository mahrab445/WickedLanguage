#include "symbol_table.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================
            Global Variables
========================================= */

Symbol symbolTable[MAX_SYMBOLS];

int symbolCount = 0;

/* =========================================
            Find Symbol
========================================= */

int find_symbol(char *name)
{
    int i;

    for(i = 0; i < symbolCount; i++)
    {
        if(strcmp(symbolTable[i].name, name) == 0)
        {
            return i;
        }
    }

    return -1;
}

/* =========================================
        Internal Error Functions
========================================= */

static void symbol_exists(char *name)
{
    printf("\nSemantic Error : Variable '%s' already declared.\n", name);
}

static void symbol_not_found(char *name)
{
    printf("\nSemantic Error : Variable '%s' not declared.\n", name);
}

/* =========================================
        Create New Symbol
========================================= */

static int create_symbol(char *name, DataType type)
{
    if(symbolCount >= MAX_SYMBOLS)
    {
        printf("\nSymbol Table Full.\n");
        exit(1);
    }

    if(find_symbol(name) != -1)
    {
        symbol_exists(name);
        return -1;
    }

    strcpy(symbolTable[symbolCount].name, name);

    symbolTable[symbolCount].type = type;

    symbolTable[symbolCount].intValue = 0;

    symbolTable[symbolCount].floatValue = 0.0f;

    symbolTable[symbolCount].charValue = '\0';

    strcpy(symbolTable[symbolCount].stringValue, "");

    symbolTable[symbolCount].boolValue = 0;

    // Array Properties Reset
    symbolTable[symbolCount].arraySize = 0;
    symbolTable[symbolCount].cols = 0; 
    symbolTable[symbolCount].arrayData = NULL;

    symbolCount++;

    return symbolCount - 1;
}

/* =========================================
        Type Checking
========================================= */

static int check_type(int index, DataType type)
{
    if(index == -1)
    {
        return 0;
    }

    if(symbolTable[index].type != type)
    {
        printf("\nType Error : '%s'\n", symbolTable[index].name);

        return 0;
    }

    return 1;
}

/* =========================================
            Insert Integer
========================================= */

void insert_int(char *name, int value)
{
    int index;

    index = create_symbol(name, TYPE_INT);

    if(index == -1)
        return;

    symbolTable[index].intValue = value;
}


/* =========================================
            Insert Float
========================================= */

void insert_float(char *name, float value)
{
    int index;

    index = create_symbol(name, TYPE_FLOAT);

    if(index == -1)
        return;

    symbolTable[index].floatValue = value;
}


/* =========================================
            Insert Character
========================================= */

void insert_char(char *name, char value)
{
    int index;

    index = create_symbol(name, TYPE_CHAR);

    if(index == -1)
        return;

    symbolTable[index].charValue = value;
}


/* =========================================
            Insert String
========================================= */

void insert_string(char *name, char *value)
{
    int index;

    index = create_symbol(name, TYPE_STRING);

    if(index == -1)
        return;

    strcpy(symbolTable[index].stringValue, value);
}


/* =========================================
            Insert Boolean
========================================= */

void insert_bool(char *name, int value)
{
    int index;

    index = create_symbol(name, TYPE_BOOL);

    if(index == -1)
        return;

    symbolTable[index].boolValue = value != 0 ? 1 : 0;
}

/* =========================================
            Array Implementation (1D & 2D) - Updated to float*
========================================= */

void insert_array(char *name, int size)
{
    int index;

    if (size <= 0)
    {
        printf("\nSemantic Error : Invalid array size %d for '%s'\n", size, name);
        return;
    }

    index = create_symbol(name, TYPE_ARRAY);

    if(index == -1)
        return;

    symbolTable[index].arraySize = size;
    symbolTable[index].cols = 0; 
    symbolTable[index].arrayData = (float*) calloc(size, sizeof(float));
}

void insert_array2d(char *name, int rows, int cols)
{
    int index;

    if (rows <= 0 || cols <= 0)
    {
        printf("\nSemantic Error : Invalid 2D array dimensions [%d][%d] for '%s'\n", rows, cols, name);
        return;
    }

    index = create_symbol(name, TYPE_ARRAY);

    if(index == -1)
        return;

    int total_elements = rows * cols;
    symbolTable[index].arraySize = total_elements;
    symbolTable[index].cols = cols;
    symbolTable[index].arrayData = (float*) calloc(total_elements, sizeof(float));
}

int get_array_cols(char *name)
{
    int index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return 0;
    }

    if(!check_type(index, TYPE_ARRAY))
        return 0;

    return symbolTable[index].cols;
}

void update_array_element(char *name, int array_index, float value)
{
    int index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_ARRAY))
        return;

    if(array_index < 0 || array_index >= symbolTable[index].arraySize)
    {
        printf("\nRuntime Error : Array Index Out Of Bounds '%s[%d]'\n", name, array_index);
        return;
    }

    symbolTable[index].arrayData[array_index] = value;
}

float get_array_element(char *name, int array_index)
{
    int index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return 0.0f;
    }

    if(!check_type(index, TYPE_ARRAY))
        return 0.0f;

    if(array_index < 0 || array_index >= symbolTable[index].arraySize)
    {
        printf("\nRuntime Error : Array Index Out Of Bounds '%s[%d]'\n", name, array_index);
        return 0.0f;
    }

    return symbolTable[index].arrayData[array_index];
}

/* =========================================
            Update Integer
========================================= */

void update_int(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(symbolTable[index].type == TYPE_INT)
    {
        symbolTable[index].intValue = value;
    }
    else if(symbolTable[index].type == TYPE_BOOL)
    {
        symbolTable[index].boolValue = (value != 0) ? 1 : 0;
    }
    else
    {
        printf("\nType Error : '%s'\n", symbolTable[index].name);
    }
}


/* =========================================
            Update Float
========================================= */

void update_float(char *name, float value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_FLOAT))
        return;

    symbolTable[index].floatValue = value;
}


/* =========================================
            Update Character
========================================= */

void update_char(char *name, char value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_CHAR))
        return;

    symbolTable[index].charValue = value;
}


/* =========================================
            Update String
========================================= */

void update_string(char *name, char *value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_STRING))
        return;

    strcpy(symbolTable[index].stringValue, value);
}


/* =========================================
            Update Boolean
========================================= */

void update_bool(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_BOOL))
        return;

    symbolTable[index].boolValue = value != 0 ? 1 : 0;
}


/* =========================================
            Get Integer
========================================= */

int get_int(char *name)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return 0;
    }

    if(symbolTable[index].type == TYPE_INT)
    {
        return symbolTable[index].intValue;
    }
    if(symbolTable[index].type == TYPE_BOOL)
    {
        return symbolTable[index].boolValue;
    }

    printf("\nType Error : '%s'\n", symbolTable[index].name);
    return 0;
}


/* =========================================
            Get Float
========================================= */

float get_float(char *name)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return 0.0f;
    }

    return symbolTable[index].floatValue;
}


/* =========================================
            Get Character
========================================= */

char get_char(char *name)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return '\0';
    }

    return symbolTable[index].charValue;
}


/* =========================================
            Get String
========================================= */

char* get_string(char *name)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return "";
    }

    return symbolTable[index].stringValue;
}


/* =========================================
            Get Boolean
========================================= */

int get_bool(char *name)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return 0;
    }

    return symbolTable[index].boolValue;
}

/* =========================================
            Add Assignment (+=)
========================================= */

void add_assign(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_INT))
        return;

    symbolTable[index].intValue += value;
}


/* =========================================
            Sub Assignment (-=)
========================================= */

void sub_assign(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_INT))
        return;

    symbolTable[index].intValue -= value;
}


/* =========================================
            Multiply Assignment (*=)
========================================= */

void mul_assign(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(!check_type(index, TYPE_INT))
        return;

    symbolTable[index].intValue *= value;
}


/* =========================================
            Division Assignment (/=)
========================================= */

void div_assign(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(value == 0)
    {
        printf("\nRuntime Error : Division by zero\n");
        return;
    }

    if(!check_type(index, TYPE_INT))
        return;

    symbolTable[index].intValue /= value;
}


/* =========================================
            Mod Assignment (%=)
========================================= */

void mod_assign(char *name, int value)
{
    int index;

    index = find_symbol(name);

    if(index == -1)
    {
        symbol_not_found(name);
        return;
    }

    if(value == 0)
    {
        printf("\nRuntime Error : Mod by zero\n");
        return;
    }

    if(!check_type(index, TYPE_INT))
        return;

    symbolTable[index].intValue %= value;
}