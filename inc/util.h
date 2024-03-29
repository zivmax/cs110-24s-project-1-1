#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stdio.h>

#define ASSEMBLER_ERROR -1
#define ASSEMBLER_CORRECT 0

// Constants
static const char *ABI[] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7",
    "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11",
    "t3", "t4", "t5", "t6"};

static const char *INST[] = {
    "add", "mul", "sub", "sll", "mulh", "slt", "sltu", "xor", "div", "srl", "sra", "or", "rem", "and",
    "lb", "lh", "lw", "lbu", "lhu", "addi", "slli", "slti", "sltiu", "xori", "srli", "srai", "ori",
    "andi", "jalr", "ecall", "sb", "sh", "sw", "beq", "bne", "blt", "bge", "bltu", "bgeu", "auipc",
    "lui", "jal", "beqz", "bnez", "j", "jr", "li", "mv"};

static const char *PSEUDO_INST[] = {
    "beqz", "bnez", "j", "jr", "li", "mv"};

// Token types
typedef enum {
    TOKEN_UNKNOWN,
    TOKEN_INSTRUCTION,
    TOKEN_REGISTER,
    TOKEN_IMMEDIATE,
    TOKEN_ADDRESSING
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
        struct ASTNode *fir;   // Destination register or Destination address offset
        struct ASTNode *sec;   // Left source register
        struct ASTNode *thi;   // Right source register
        struct ASTNode *relay; // For pseudo instructions
} ASTNode;

void freeAST(ASTNode **node);

typedef uint32_t machineCode;

// Function to parse tokens and construct the AST
int parse(Token *tokens, ASTNode *ast_root);

// Function to encode an AST into machine codes
int encode_AST(ASTNode *ast_root, machineCode *machine_codes);

// Function to encode an instruction node into machine code
machineCode encode_base(ASTNode *instruction_node);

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
