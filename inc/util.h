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

#define ADD 0
#define MUL 1
#define SUB 2
#define SLL 3
#define MULH 4
#define SLT 5
#define SLTU 6
#define XOR 7
#define DIV 8
#define SRL 9
#define SRA 10
#define OR 11
#define REM 12
#define AND 13
#define LB 14
#define LH 15
#define LW 16
#define LBU 17
#define LHU 18
#define ADDI 19
#define SLLI 20
#define SLTI 21
#define SLTIU 22
#define XORI 23
#define SRLI 24
#define SRAI 25
#define ORI 26
#define ANDI 27
#define JALR 28
#define ECALL 29
#define SB 30
#define SH 31
#define SW 32
#define BEQ 33
#define BNE 34
#define BLT 35
#define BGE 36
#define BLTU 37
#define BGEU 38
#define AUIPC 39
#define LUI 40
#define JAL 41
#define BEQZ 42
#define BNEZ 43
#define J 44
#define JR 45
#define LI 46
#define MV 47

// Token types
typedef enum {
    TOKEN_UNKNOWN,
    TOKEN_INST,
    TOKEN_REG,
    TOKEN_IMME,
    TOKEN_ADDR
} TokenType;

// Token structure
typedef struct
{
        TokenType type;
        char text[16]; // Assuming no token is longer than 63 characters
} Token;

// AST Node types
typedef enum {
    NODE_UNKNOWN,
    NODE_INST_R,
    NODE_INST_I,
    NODE_INST_S,
    NODE_INST_SB,
    NODE_INST_U,
    NODE_INST_UJ,
    NODE_INST_PSEUDO,
    NODE_INST,
    NODE_REG,
    NODE_IMME,
    NODE_ADDR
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


typedef uint32_t machineCode;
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
size_t tokenize(char *line, Token *toks);


/**
 * Parses an array of tokens and constructs an abstract syntax tree (AST).
 *
 * @param tokens The array of tokens to be parsed.
 * @param ast_root A pointer to the root of the AST.
 * @return The size of the parsed tokens.
 */
size_t parse(Token *tokens, ASTNode *ast_root);

/**
 * Encodes the given AST (Abstract Syntax Tree) into machine code.
 *
 * @param ast_root The root node of the AST.
 * @param codes    A pointer to the machineCode struct that will store the encoded machine code.
 *
 * @return The size of the encoded machine code in bytes.
 */
size_t encode(ASTNode *ast_root, machineCode **codes);

/**
 * Frees the memory allocated for an Abstract Syntax Tree (AST) node and its children.
 *
 * @param node A pointer to a pointer to the AST node to be freed.
 */
void free_AST(ASTNode **node);

/**
 * Writes the hexadecimal representation of the given code to the specified file.
 *
 * @param file_ The file to write the code to.
 * @param code The code to be written.
 */
void dump_code(FILE *file_, uint32_t code);

/**
 * Writes an error message indicating an assembling error to the specified file.
 *
 * @param file_ The file to write the error message to.
 */
void dump_error_information(FILE *file_);

#endif
