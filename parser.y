%{

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "symbol_table.h"

extern int yylex();
extern FILE *yyin;
extern int yylineno;

void yyerror(const char *msg);

/* =====================================================
               AST STRUCTURES
===================================================== */
typedef enum {
    NODE_INT, NODE_FLOAT, NODE_CHAR, NODE_STRING, NODE_BOOL,
    NODE_VAR, NODE_ASSIGN, NODE_PRINT, NODE_SCAN,
    NODE_IF, NODE_WHILE, NODE_FOR, NODE_SEQ, NODE_BINOP, NODE_NOT,
    NODE_ARRAY_DECL, NODE_ARRAY_ACCESS, NODE_ARRAY_ASSIGN,
    NODE_ARRAY2D_DECL, NODE_ARRAY2D_ACCESS, NODE_ARRAY2D_ASSIGN,
    NODE_ARRAY_INIT, NODE_ARRAY2D_INIT, NODE_POWER,
    NODE_FUNCTION, NODE_RETURN, NODE_FUNC_CALL
} NodeType;

typedef struct ASTNode {
    NodeType type;
    int ival;
    float fval;
    char cval;
    char *sval;
    int op;                     
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *extra;      
    struct ASTNode *body;       
} ASTNode;

/* AST Node Creation Helper Functions */
ASTNode* make_int_node(int val);
ASTNode* make_float_node(float val);
ASTNode* make_char_node(char val);
ASTNode* make_string_node(char *str);
ASTNode* make_var_node(char *name);
ASTNode* make_binop_node(int op, ASTNode *left, ASTNode *right);
ASTNode* make_assign_node(char *name, int assign_type, ASTNode *expr);
ASTNode* make_print_node(char *str, ASTNode *expr, char *var_name);
ASTNode* make_scan_node(char *var_name, ASTNode *index_expr, ASTNode *col_expr);
ASTNode* make_if_node(ASTNode *cond, ASTNode *then_block, ASTNode *else_block);
ASTNode* make_while_node(ASTNode *cond, ASTNode *body);
ASTNode* make_for_node(ASTNode *init, ASTNode *cond, ASTNode *step, ASTNode *body);
ASTNode* make_seq_node(ASTNode *left, ASTNode *right);
ASTNode* make_power_node(ASTNode *base, ASTNode *exp);

/* Function Helpers */
ASTNode* make_function_node(char *name, ASTNode *body);
ASTNode* make_return_node(ASTNode *expr);
ASTNode* make_func_call_node(char *name);

/* Array Helpers */
ASTNode* make_array_decl_node(char *name, int size);
ASTNode* make_array_access_node(char *name, ASTNode *index_expr);
ASTNode* make_array_assign_node(char *name, ASTNode *index_expr, int assign_type, ASTNode *val_expr);
ASTNode* make_array2d_decl_node(char *name, int rows, int cols);
ASTNode* make_array2d_access_node(char *name, ASTNode *row_expr, ASTNode *col_expr);
ASTNode* make_array2d_assign_node(char *name, ASTNode *row_expr, ASTNode *col_expr, int assign_type, ASTNode *val_expr);
ASTNode* make_array_init_node(char *name, int size, ASTNode *list);
ASTNode* make_array2d_init_node(char *name, int rows, int cols, ASTNode *list);

/* AST Execution Functions */
float eval_ast_float(ASTNode *node);
void execute_ast(ASTNode *node);

/* Global storage for function definitions */
#define MAX_FUNCTIONS 100
typedef struct {
    char *name;
    ASTNode *body;
} FunctionDef;

FunctionDef functionTable[MAX_FUNCTIONS];
int functionCount = 0;

void add_function(char *name, ASTNode *body) {
    if (functionCount < MAX_FUNCTIONS) {
        functionTable[functionCount].name = strdup(name);
        functionTable[functionCount].body = body;
        functionCount++;
    }
}

ASTNode* find_function(char *name) {
    for (int i = 0; i < functionCount; i++) {
        if (strcmp(functionTable[i].name, name) == 0) {
            return functionTable[i].body;
        }
    }
    return NULL;
}

/* Global flag and variable for handling return statements inside functions */
int return_triggered = 0;
float return_value = 0.0f;

%}

/* =====================================================
                    YYSTYPE
===================================================== */

%union
{
    int    ival;
    float    fval;
    char    cval;
    char   *sval;
    struct ASTNode *node;
}

/* =====================================================
                    TOKENS
===================================================== */

%token INT FLOAT_TYPE CHAR_TYPE STRING_TYPE BOOL_TYPE
%token PRINT SCAN
%token IF ELSE WHILE FOR
%token FUNCTION RETURN BREAK CONTINUE
%token TRUE FALSE
%token POWER

%token <ival> INTEGER_LITERAL
%token <fval> FLOAT_LITERAL
%token <cval> CHAR_LITERAL
%token <sval> STRING_LITERAL IDENTIFIER

%token EQ NEQ GTE LTE AND OR NOT
%token INC DEC ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN

/* =====================================================
                    NON TERMINALS
===================================================== */

%type <node> program statements statement declaration assignment
%type <node> print_statement scan_statement if_statement while_statement for_statement block
%type <node> expression condition print_args print_arg
%type <node> array_literal_list array_literal_row array_literal_matrix
%type <node> function_declaration return_statement function_call

/* =====================================================
                    PRECEDENCE
===================================================== */

%left OR
%left AND

%left EQ NEQ
%left '<' '>' GTE LTE

%left '+' '-'
%left '*' '/' '%'

%right NOT
%right '=' ADD_ASSIGN SUB_ASSIGN MUL_ASSIGN DIV_ASSIGN MOD_ASSIGN
%right UMINUS

%nonassoc LOWER_THAN_ELSE
%nonassoc ELSE

%%

/* =====================================================
                    PROGRAM
===================================================== */

program
    : statements
        {
            execute_ast($1);
        }
    ;

/* =====================================================
                    STATEMENTS
===================================================== */

statements
    : statements statement
        { $$ = make_seq_node($1, $2); }
    | /* empty */
        { $$ = NULL; }
    ;

statement
    : declaration ';'       { $$ = $1; }
    | assignment ';'        { $$ = $1; }
    | print_statement ';' { $$ = $1; }
    | scan_statement ';'   { $$ = $1; }
    | if_statement         { $$ = $1; }
    | while_statement      { $$ = $1; }
    | for_statement        { $$ = $1; }
    | function_declaration { $$ = $1; }
    | return_statement ';' { $$ = $1; }
    | function_call ';'    { $$ = $1; }
    | ';'                  { $$ = NULL; }
    | error ';'            { yyerrok; $$ = NULL; } 
    ;

/* =====================================================
                    FUNCTION RULES
===================================================== */

function_declaration
    : FUNCTION INT IDENTIFIER '(' ')' block
        {
            add_function($3, $6);
            $$ = NULL;
        }
    | FUNCTION FLOAT_TYPE IDENTIFIER '(' ')' block
        {
            add_function($3, $6);
            $$ = NULL;
        }
    ;

return_statement
    : RETURN expression
        { $$ = make_return_node($2); }
    ;

function_call
    : IDENTIFIER '(' ')'
        { $$ = make_func_call_node($1); }
    ;

/* =====================================================
                    DECLARATION
===================================================== */

declaration
    : INT IDENTIFIER
        { 
            insert_int($2, 0); 
            $$ = NULL; 
        }
    | INT IDENTIFIER '[' INTEGER_LITERAL ']'
        { 
            $$ = make_array_decl_node($2, $4); 
        }
    | INT IDENTIFIER '[' INTEGER_LITERAL ']' '=' '{' array_literal_list '}'
        {
            $$ = make_array_init_node($2, $4, $8);
        }
    | INT IDENTIFIER '[' INTEGER_LITERAL ']' '[' INTEGER_LITERAL ']'
        { 
            $$ = make_array2d_decl_node($2, $4, $7); 
        }
    | INT IDENTIFIER '[' INTEGER_LITERAL ']' '[' INTEGER_LITERAL ']' '=' '{' array_literal_matrix '}'
        {
            $$ = make_array2d_init_node($2, $4, $7, $11);
        }
    | INT IDENTIFIER '=' expression
        { 
            insert_int($2, 0); 
            $$ = make_assign_node($2, '=', $4); 
        }
    | FLOAT_TYPE IDENTIFIER
        { 
            insert_float($2, 0.0f); 
            $$ = NULL; 
        }
    | FLOAT_TYPE IDENTIFIER '[' INTEGER_LITERAL ']'
        { 
            $$ = make_array_decl_node($2, $4); 
        }
    | FLOAT_TYPE IDENTIFIER '[' INTEGER_LITERAL ']' '=' '{' array_literal_list '}'
        {
            $$ = make_array_init_node($2, $4, $8);
        }
    | FLOAT_TYPE IDENTIFIER '[' INTEGER_LITERAL ']' '[' INTEGER_LITERAL ']'
        { 
            $$ = make_array2d_decl_node($2, $4, $7); 
        }
    | FLOAT_TYPE IDENTIFIER '[' INTEGER_LITERAL ']' '[' INTEGER_LITERAL ']' '=' '{' array_literal_matrix '}'
        {
            $$ = make_array2d_init_node($2, $4, $7, $11);
        }
    | FLOAT_TYPE IDENTIFIER '=' expression
        { 
            insert_float($2, 0.0f); 
            $$ = make_assign_node($2, '=', $4); 
        }
    | CHAR_TYPE IDENTIFIER
        { 
            insert_char($2, '\0'); 
            $$ = NULL; 
        }
    | CHAR_TYPE IDENTIFIER '=' CHAR_LITERAL
        { 
            insert_char($2, $4); 
            $$ = NULL; 
        }
    | STRING_TYPE IDENTIFIER '=' STRING_LITERAL
        { 
            insert_string($2, $4); 
            $$ = NULL; 
        }
    | BOOL_TYPE IDENTIFIER
        {
            insert_bool($2, 0);
            $$ = NULL;
        }
    | BOOL_TYPE IDENTIFIER '=' condition
        { 
            insert_bool($2, 0); 
            $$ = make_assign_node($2, '=', $4); 
        }
    ;


array_literal_list
    : array_literal_list ',' expression
        { $$ = make_seq_node($1, $3); }
    | expression
        { $$ = $1; }
    ;

array_literal_row
    : '{' array_literal_list '}'
        { $$ = $2; }
    ;

array_literal_matrix
    : array_literal_matrix ',' array_literal_row
        { $$ = make_seq_node($1, $3); }
    | array_literal_row
        { $$ = $1; }
    ;

/* =====================================================
                    ASSIGNMENT
===================================================== */

assignment
    : IDENTIFIER '=' condition
        { $$ = make_assign_node($1, '=', $3); }
    | IDENTIFIER ADD_ASSIGN expression
        { $$ = make_assign_node($1, ADD_ASSIGN, $3); }
    | IDENTIFIER SUB_ASSIGN expression
        { $$ = make_assign_node($1, SUB_ASSIGN, $3); }
    | IDENTIFIER MUL_ASSIGN expression
        { $$ = make_assign_node($1, MUL_ASSIGN, $3); }
    | IDENTIFIER DIV_ASSIGN expression
        { $$ = make_assign_node($1, DIV_ASSIGN, $3); }
    | IDENTIFIER MOD_ASSIGN expression
        { $$ = make_assign_node($1, MOD_ASSIGN, $3); }
    | IDENTIFIER '[' expression ']' '=' expression
        { $$ = make_array_assign_node($1, $3, '=', $6); }
    | IDENTIFIER '[' expression ']' ADD_ASSIGN expression
        { $$ = make_array_assign_node($1, $3, ADD_ASSIGN, $6); }
    | IDENTIFIER '[' expression ']' SUB_ASSIGN expression
        { $$ = make_array_assign_node($1, $3, SUB_ASSIGN, $6); }
    | IDENTIFIER '[' expression ']' '[' expression ']' '=' expression
        { $$ = make_array2d_assign_node($1, $3, $6, '=', $9); }
    | IDENTIFIER '[' expression ']' '[' expression ']' ADD_ASSIGN expression
        { $$ = make_array2d_assign_node($1, $3, $6, ADD_ASSIGN, $9); }
    | IDENTIFIER '[' expression ']' '[' expression ']' SUB_ASSIGN expression
        { $$ = make_array2d_assign_node($1, $3, $6, SUB_ASSIGN, $9); }
    ;

/* =====================================================
                    EXPRESSION
===================================================== */

expression
    : INTEGER_LITERAL              { $$ = make_int_node($1); }
    | FLOAT_LITERAL                { $$ = make_float_node($1); }
    | CHAR_LITERAL                 { $$ = make_char_node($1); }
    | TRUE                         { $$ = make_int_node(1); }
    | FALSE                        { $$ = make_int_node(0); }
    | IDENTIFIER                   { $$ = make_var_node($1); }
    | IDENTIFIER '[' expression ']' { $$ = make_array_access_node($1, $3); }
    | IDENTIFIER '[' expression ']' '[' expression ']' { $$ = make_array2d_access_node($1, $3, $6); }
    | POWER '(' expression ',' expression ')' { $$ = make_power_node($3, $5); }
    | IDENTIFIER '(' ')'           { $$ = make_func_call_node($1); }
    | '(' condition ')'            { $$ = $2; }
    | '-' expression %prec UMINUS { $$ = make_binop_node('-', make_int_node(0), $2); }
    | expression '+' expression { $$ = make_binop_node('+', $1, $3); }
    | expression '-' expression { $$ = make_binop_node('-', $1, $3); }
    | expression '*' expression { $$ = make_binop_node('*', $1, $3); }
    | expression '/' expression { $$ = make_binop_node('/', $1, $3); }
    | expression '%' expression { $$ = make_binop_node('%', $1, $3); }
    ;

/* =====================================================
                    CONDITION
===================================================== */

condition
    : expression                           { $$ = $1; }
    | condition EQ condition     { $$ = make_binop_node(EQ, $1, $3); }
    | condition NEQ condition    { $$ = make_binop_node(NEQ, $1, $3); }
    | condition '>' condition    { $$ = make_binop_node('>', $1, $3); }
    | condition '<' condition    { $$ = make_binop_node('<', $1, $3); }
    | condition GTE condition    { $$ = make_binop_node(GTE, $1, $3); }
    | condition LTE condition    { $$ = make_binop_node(LTE, $1, $3); }
    | condition AND condition    { $$ = make_binop_node(AND, $1, $3); }
    | condition OR condition     { $$ = make_binop_node(OR, $1, $3); }
    | NOT condition              { $$ = make_binop_node(NOT, $2, NULL); }
    ;

/* =====================================================
                    PRINT & SCAN
===================================================== */

print_statement
    : PRINT '(' print_args ')'
        { $$ = make_print_node(NULL, $3, NULL); }
    ;

print_args
    : print_args ',' print_arg
        { $$ = make_seq_node($1, $3); }
    | print_arg
        { $$ = $1; }
    ;

print_arg
    : STRING_LITERAL
        { $$ = make_string_node($1); }
    | condition
        { $$ = $1; }
    ;

scan_statement
    : SCAN '(' IDENTIFIER ')'
        { $$ = make_scan_node($3, NULL, NULL); }
    | SCAN '(' IDENTIFIER '[' expression ']' ')'
        { $$ = make_scan_node($3, $5, NULL); }
    | SCAN '(' IDENTIFIER '[' expression ']' '[' expression ']' ')'
        { $$ = make_scan_node($3, $5, $8); }
    ;

/* =====================================================
                    BLOCK & CONTROL FLOW
===================================================== */

block
    : '{' statements '}' { $$ = $2; }
    ;

if_statement
    : IF '(' condition ')' block %prec LOWER_THAN_ELSE
        { $$ = make_if_node($3, $5, NULL); }
    | IF '(' condition ')' block ELSE block
        { $$ = make_if_node($3, $5, $7); }
    | IF '(' condition ')' block ELSE if_statement
        { $$ = make_if_node($3, $5, $7); }
    ;

while_statement
    : WHILE '(' condition ')' block
        { $$ = make_while_node($3, $5); }
    ;

for_statement
    : FOR '(' assignment ';' condition ';' assignment ')' block
        { $$ = make_for_node($3, $5, $7, $9); }
    ;

%%

/* =====================================================
    AST HELPER IMPLEMENTATIONS
===================================================== */

ASTNode* make_int_node(int val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_INT; n->ival = val;
    return n;
}

ASTNode* make_float_node(float val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FLOAT; n->fval = val;
    return n;
}

ASTNode* make_char_node(char val) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_CHAR; n->cval = val;
    return n;
}

ASTNode* make_string_node(char *str) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_STRING; n->sval = strdup(str);
    return n;
}

ASTNode* make_var_node(char *name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_VAR; n->sval = strdup(name);
    return n;
}

ASTNode* make_binop_node(int op, ASTNode *left, ASTNode *right) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_BINOP; n->op = op; n->left = left; n->right = right;
    return n;
}

ASTNode* make_power_node(ASTNode *base, ASTNode *exp) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_POWER; n->left = base; n->right = exp;
    return n;
}

ASTNode* make_function_node(char *name, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FUNCTION; n->sval = strdup(name); n->body = body;
    return n;
}

ASTNode* make_return_node(ASTNode *expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_RETURN; n->left = expr;
    return n;
}

ASTNode* make_func_call_node(char *name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FUNC_CALL; n->sval = strdup(name);
    return n;
}

ASTNode* make_assign_node(char *name, int assign_type, ASTNode *expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = expr;
    return n;
}

ASTNode* make_print_node(char *str, ASTNode *expr, char *var_name) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_PRINT; 
    if (str) n->sval = strdup(str);
    if (var_name) n->extra = make_var_node(var_name);
    n->left = expr;
    return n;
}

ASTNode* make_scan_node(char *var_name, ASTNode *index_expr, ASTNode *col_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_SCAN; 
    n->sval = strdup(var_name);
    n->left = index_expr;
    n->extra = col_expr;
    return n;
}

ASTNode* make_seq_node(ASTNode *left, ASTNode *right) {
    if (!left) return right;
    if (!right) return left;
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_SEQ; n->left = left; n->right = right;
    return n;
}

ASTNode* make_if_node(ASTNode *cond, ASTNode *then_block, ASTNode *else_block) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_IF; n->left = cond; n->body = then_block; n->right = else_block;
    return n;
}

ASTNode* make_while_node(ASTNode *cond, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_WHILE; n->left = cond; n->body = body;
    return n;
}

ASTNode* make_for_node(ASTNode *init, ASTNode *cond, ASTNode *step, ASTNode *body) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_FOR; n->left = init; n->right = cond; n->extra = step; n->body = body;
    return n;
}

ASTNode* make_array_decl_node(char *name, int size) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_DECL; n->sval = strdup(name); n->ival = size;
    return n;
}

ASTNode* make_array_access_node(char *name, ASTNode *index_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_ACCESS; n->sval = strdup(name); n->left = index_expr;
    return n;
}

ASTNode* make_array_assign_node(char *name, ASTNode *index_expr, int assign_type, ASTNode *val_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = index_expr; n->right = val_expr;
    return n;
}

ASTNode* make_array2d_decl_node(char *name, int rows, int cols) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_DECL; n->sval = strdup(name); n->ival = rows; n->op = cols;
    return n;
}

ASTNode* make_array2d_access_node(char *name, ASTNode *row_expr, ASTNode *col_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_ACCESS; n->sval = strdup(name); n->left = row_expr; n->extra = col_expr;
    return n;
}

ASTNode* make_array2d_assign_node(char *name, ASTNode *row_expr, ASTNode *col_expr, int assign_type, ASTNode *val_expr) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_ASSIGN; n->sval = strdup(name); n->op = assign_type; n->left = row_expr; n->extra = col_expr; n->right = val_expr;
    return n;
}

ASTNode* make_array_init_node(char *name, int size, ASTNode *list) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY_INIT; n->sval = strdup(name); n->ival = size; n->left = list;
    return n;
}

ASTNode* make_array2d_init_node(char *name, int rows, int cols, ASTNode *list) {
    ASTNode *n = (ASTNode*)calloc(1, sizeof(ASTNode));
    n->type = NODE_ARRAY2D_INIT; n->sval = strdup(name); n->ival = rows; n->op = cols; n->left = list;
    return n;
}

/* Helper to fill values recursively from SEQ nodes into arrays */
void fill_array_from_seq(char *name, int *idx, ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_SEQ) {
        fill_array_from_seq(name, idx, node->left);
        fill_array_from_seq(name, idx, node->right);
    } else {
        float val = eval_ast_float(node);
        update_array_element(name, (*idx)++, val);
    }
}

/* =====================================================
    AST EVALUATION & EXECUTION
===================================================== */

float eval_ast_float(ASTNode *node) {
    if (!node) return 0.0f;

    switch (node->type) {
        case NODE_INT: return (float)node->ival;
        case NODE_FLOAT: return node->fval;
        case NODE_CHAR: return (float)node->cval;
        case NODE_VAR: {
            int idx = find_symbol(node->sval);
            if (idx != -1) {
                if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                    return (float)get_int(node->sval);
                } else if (symbolTable[idx].type == TYPE_FLOAT) {
                    return get_float(node->sval);
                } else if (symbolTable[idx].type == TYPE_CHAR) {
                    return (float)get_char(node->sval);
                }
            }
            return 0.0f;
        }
        case NODE_POWER: {
            float base = eval_ast_float(node->left);
            float exp = eval_ast_float(node->right);
            return (float)pow(base, exp);
        }
        case NODE_FUNC_CALL: {
            ASTNode *body = find_function(node->sval);
            if (body) {
                int old_return_triggered = return_triggered;
                float old_return_value = return_value;

                return_triggered = 0;
                return_value = 0.0f;

                execute_ast(body);

                float res = return_value;
                return_triggered = old_return_triggered;
                return_value = old_return_value;
                return res;
            }
            return 0.0f;
        }
        case NODE_ARRAY_ACCESS: {
            int idx = (int)eval_ast_float(node->left);
            return get_array_element(node->sval, idx);
        }
        case NODE_ARRAY2D_ACCESS: {
            int r = (int)eval_ast_float(node->left);
            int c = (int)eval_ast_float(node->extra);
            int cols = get_array_cols(node->sval);
            if (cols <= 0) cols = 100;
            int flat_idx = (r * cols) + c;
            return get_array_element(node->sval, flat_idx);
        }
        case NODE_BINOP: {
            float l = eval_ast_float(node->left);
            float r = node->right ? eval_ast_float(node->right) : 0.0f;
            switch (node->op) {
                case '+': return l + r;
                case '-': return l - r;
                case '*': return l * r;
                case '/': 
                    if (r == 0.0f) {
                        printf("\nRuntime Error : Division by zero!\n");
                        return 0.0f;
                    }
                    return l / r; 
                case '%': 
                    if ((int)r == 0) {
                        printf("\nRuntime Error : Modulo by zero!\n");
                        return 0.0f;
                    }
                    return (float)((int)l % (int)r);
                case EQ:  return l == r;
                case NEQ: return l != r;
                case '>': return l > r;
                case '<': return l < r;
                case GTE: return l >= r;
                case LTE: return l <= r;
                case AND: return l && r;
                case OR:  return l || r;
                case NOT: return !l;
            }
        }
        default: return 0.0f;
    }
}

void print_single_arg(ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_STRING) {
        printf("%s", node->sval);
    } else if (node->type == NODE_CHAR) {
        printf("%c", node->cval);
    } else if (node->type == NODE_VAR) {
        int idx = find_symbol(node->sval);
        if (idx != -1 && symbolTable[idx].type == TYPE_CHAR) {
            printf("%c", get_char(node->sval));
            return;
        }
        float val = eval_ast_float(node);
        if (val == (int)val) {
            printf("%d", (int)val);
        } else {
            printf("%.2f", val);
        }
    } else {
        float val = eval_ast_float(node);
        if (val == (int)val) {
            printf("%d", (int)val);
        } else {
            printf("%.2f", val);
        }
    }
}

void execute_print_args(ASTNode *node) {
    if (!node) return;
    if (node->type == NODE_SEQ) {
        execute_print_args(node->left);
        execute_print_args(node->right);
    } else {
        print_single_arg(node);
    }
}

void execute_ast(ASTNode *node) {
    if (!node || return_triggered) return;

    switch (node->type) {
        case NODE_SEQ:
            execute_ast(node->left);
            if (!return_triggered) {
                execute_ast(node->right);
            }
            break;

        case NODE_RETURN:
            return_value = eval_ast_float(node->left);
            return_triggered = 1;
            break;

        case NODE_FUNC_CALL:
            eval_ast_float(node);
            break;

        case NODE_ARRAY_DECL:
            insert_array(node->sval, node->ival);
            break;

        case NODE_ARRAY2D_DECL: {
            int rows = node->ival;
            int cols = node->op;
            insert_array2d(node->sval, rows, cols);
            break;
        }

        case NODE_ARRAY_INIT: {
            insert_array(node->sval, node->ival);
            int idx = 0;
            fill_array_from_seq(node->sval, &idx, node->left);
            break;
        }

        case NODE_ARRAY2D_INIT: {
            int rows = node->ival;
            int cols = node->op;
            insert_array2d(node->sval, rows, cols);
            int flat_idx = 0;
            fill_array_from_seq(node->sval, &flat_idx, node->left);
            break;
        }

        case NODE_ARRAY_ASSIGN: {
            int idx = (int)eval_ast_float(node->left);
            float val = eval_ast_float(node->right);
            if (node->op == '=') {
                update_array_element(node->sval, idx, val);
            } else if (node->op == ADD_ASSIGN) {
                float current = get_array_element(node->sval, idx);
                update_array_element(node->sval, idx, current + val);
            } else if (node->op == SUB_ASSIGN) {
                float current = get_array_element(node->sval, idx);
                update_array_element(node->sval, idx, current - val);
            }
            break;
        }

        case NODE_ARRAY2D_ASSIGN: {
            int r = (int)eval_ast_float(node->left);
            int c = (int)eval_ast_float(node->extra);
            float val = eval_ast_float(node->right);
            int cols = get_array_cols(node->sval);
            if (cols <= 0) cols = 100;
            int flat_idx = (r * cols) + c;

            if (node->op == '=') {
                update_array_element(node->sval, flat_idx, val);
            } else if (node->op == ADD_ASSIGN) {
                float current = get_array_element(node->sval, flat_idx);
                update_array_element(node->sval, flat_idx, current + val);
            } else if (node->op == SUB_ASSIGN) {
                float current = get_array_element(node->sval, flat_idx);
                update_array_element(node->sval, flat_idx, current - val);
            }
            break;
        }

        case NODE_ASSIGN: {
            float val = eval_ast_float(node->left);
            int idx = find_symbol(node->sval);
            
            if (idx != -1) {
                if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                    int current = get_int(node->sval);
                    int res = current;
                    if (node->op == '=') res = (int)val;
                    else if (node->op == ADD_ASSIGN) res = current + (int)val;
                    else if (node->op == SUB_ASSIGN) res = current - (int)val;
                    else if (node->op == MUL_ASSIGN) res = current * (int)val;
                    else if (node->op == DIV_ASSIGN) res = current / (int)val;
                    else if (node->op == MOD_ASSIGN) res = current % (int)val;
                    update_int(node->sval, res);
                } else if (symbolTable[idx].type == TYPE_FLOAT) {
                    float current = get_float(node->sval);
                    float res = current;
                    if (node->op == '=') res = val;
                    else if (node->op == ADD_ASSIGN) res = current + val;
                    else if (node->op == SUB_ASSIGN) res = current - val;
                    else if (node->op == MUL_ASSIGN) res = current * val;
                    else if (node->op == DIV_ASSIGN) res = current / val;
                    else if (node->op == MOD_ASSIGN) res = (float)((int)current % (int)val);
                    update_float(node->sval, res);
                } else if (symbolTable[idx].type == TYPE_CHAR) {
                    char res = (char)val;
                    if (node->op == '=') {
                        update_char(node->sval, res);
                    }
                }
            }
            break;
        }

        case NODE_PRINT: {
            if (node->left) {
                execute_print_args(node->left);
                printf("\n");
            }
            fflush(stdout);
            break;
        }

        case NODE_SCAN: {
            char buffer[100];
            fflush(stdout);
            
            if (scanf("%s", buffer) != 1) {
                printf("\nInput Error : Invalid input!\n");
                while (getchar() != '\n'); 
                break;
            }

            float val = atof(buffer);

            if (node->left && node->extra) { 
                int r = (int)eval_ast_float(node->left);
                int c = (int)eval_ast_float(node->extra);
                int cols = get_array_cols(node->sval);
                if (cols <= 0) cols = 100;
                int flat_idx = (r * cols) + c;
                update_array_element(node->sval, flat_idx, val);
            } else if (node->left) { 
                int idx = (int)eval_ast_float(node->left);
                update_array_element(node->sval, idx, val);
            } else { 
                int idx = find_symbol(node->sval);
                if (idx != -1) {
                    if (symbolTable[idx].type == TYPE_INT || symbolTable[idx].type == TYPE_BOOL) {
                        update_int(node->sval, (int)val);
                    } else if (symbolTable[idx].type == TYPE_FLOAT) {
                        update_float(node->sval, val);
                    }
                }
            }
            fflush(stdout);
            break;
        }

        case NODE_IF:
            if (eval_ast_float(node->left)) execute_ast(node->body);
            else if (node->right) execute_ast(node->right);
            break;

        case NODE_WHILE:
            while (eval_ast_float(node->left) && !return_triggered) {
                execute_ast(node->body);
            }
            break;

        case NODE_FOR:
            execute_ast(node->left); 
            while (eval_ast_float(node->right) && !return_triggered) { 
                execute_ast(node->body);  
                execute_ast(node->extra); 
            }
            break;

        default:
            break;
    }
}

void yyerror(const char *msg) {
    fprintf(stderr, "\nSyntax Error (Line %d): %s\n", yylineno, msg);
}