#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stdio.h>

#define ASSEMBLER_ERROR -1
#define ASSEMBLER_CORRECT 0

// Token types
typedef enum {
    TOKEN_INSTRUCTION,
    TOKEN_REGISTER,
    TOKEN_IMMEDIATE,
    TOKEN_ADDRESSING,
    TOKEN_UNKNOWN
} TokenType;

// Token structure
typedef struct
{
        TokenType type;
        char text[64]; // Assuming no token is longer than 63 characters
} Token;

// Function to tokenize a single line of input
size_t tokenize(char *line, Token * toks);

// AST Node types
typedef enum {
    NODE_INSTRUCTION,
    NODE_REGISTER,
    NODE_IMMEDIATE,
    NODE_ADDRESSING
} NodeType;

// AST Node
typedef struct ASTNode
{
        NodeType type;
        char value[64];
        struct ASTNode *left;  // For binary operations, though not used here
        struct ASTNode *right; // Not used in this simplified version
} ASTNode;

// Function to parse tokens and construct the AST
ASTNode *parse(Token *tokens);

// Function to encode an instruction node into machine code
uint32_t encode_instruction(ASTNode *instruction_node);

// Helper functions for encoding different types of instructions
uint32_t encode_R(ASTNode *instruction_node);
uint32_t encode_I(ASTNode *instruction_node);
uint32_t encode_S(ASTNode *instruction_node);
uint32_t encode_SB(ASTNode *instruction_node);
uint32_t encode_U(ASTNode *instruction_node);
uint32_t encode_UJ(ASTNode *instruction_node);
uint32_t encode_PSEUDO(ASTNode *instruction_node);

void dump_code(FILE *file_, uint32_t code);

void dump_error_information(FILE *file_);

#endif
