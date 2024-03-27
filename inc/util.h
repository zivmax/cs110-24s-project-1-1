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
        char text[16]; // Assuming no token is longer than 63 characters
} Token;


/**
 * Tokenizes a given line of text.
 *
 * This function takes a line of text as input and tokenizes it into individual tokens.
 * The tokens are stored in the provided `toks` array.
 *
 * @param line The line of text to be tokenized.
 * @param toks An array of `Token` structures to store the tokens.
 * @return The number of tokens found in the line.
 */
int tokenize(char *line, Token *toks);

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
        char value[16];
        struct ASTNode *l_source;  // For binary operations, though not used here
        struct ASTNode *r_source; // Not used in this simplified version
        struct ASTNode *dest;
} ASTNode;


typedef ASTNode *ASTTree;
typedef uint32_t machineCode;
typedef machineCode *machineCodes;

// Function to parse tokens and construct the AST
int parse(Token *tokens, ASTTree ast);

// Function to encode an AST into machine codes
machineCodes encode_AST(ASTTree ast);

// Function to encode an instruction node into machine code
machineCode encode_base(ASTNode *instruction_node);
machineCodes encode_pseudo(ASTNode *instruction_node);

// Helper functions for encoding different types of instructions
machineCode encode_R(ASTNode *instruction_node);
machineCode encode_I(ASTNode *instruction_node);
machineCode encode_S(ASTNode *instruction_node);
machineCode encode_SB(ASTNode *instruction_node);
machineCode encode_U(ASTNode *instruction_node);
machineCode encode_UJ(ASTNode *instruction_node);

void dump_code(FILE *file_, uint32_t code);

void dump_error_information(FILE *file_);

#endif
