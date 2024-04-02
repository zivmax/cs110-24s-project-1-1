#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stdio.h>

#define ASSEMBLER_ERROR -1
#define ASSEMBLER_CORRECT 0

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
#define DIVU 10
#define SRA 11
#define OR 12
#define REM 13
#define AND 14
#define LB 15
#define LH 16
#define LW 17
#define LBU 18
#define LHU 19
#define ADDI 20
#define SLLI 21
#define SLTI 22
#define SLTIU 23
#define XORI 24
#define SRLI 25
#define SRAI 26
#define ORI 27
#define ANDI 28
#define JALR 29
#define ECALL 30
#define SB 31
#define SH 32
#define SW 33
#define BEQ 34
#define BNE 35
#define BLT 36
#define BGE 37
#define BLTU 38
#define BGEU 39
#define AUIPC 40
#define LUI 41
#define JAL 42
#define BEQZ 43
#define BNEZ 44
#define J 45
#define JR 46
#define LI 47
#define MV 48

#define RID(x) ((x) - ADD)
#define IID(x) ((x) - LB)
#define SID(x) ((x) - SB)
#define SBID(x) ((x) - BEQ)
#define UID(x) ((x) - AUIPC)
#define UJID(x) ((x) - JAL)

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
