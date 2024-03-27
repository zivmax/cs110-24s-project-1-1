#include "../inc/util.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper function to determine if a string represents an instruction
static bool isInstruction(const char *str)
{
    // Example check for a very limited set of instructions
    const char *instructions[] = {
        "add", "mul", "sub", "sll", "mulh", "slt", "sltu", "xor", "div", "srl", "sra", "or", "rem", "and",
        "lb", "lh", "lw", "lbu", "lhu", "addi", "slli", "slti", "sltiu", "xori", "srli", "srai", "ori",
        "andi", "jalr", "ecall", "sb", "sh", "sw", "beq", "bne", "blt", "bge", "bltu", "bgeu", "auipc",
        "lui", "jal", "beqz", "bnez", "j", "jr", "li", "mv"};

    for (int i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++)
    {
        if (strcmp(str, instructions[i]) == 0)
        {
            return true;
        }
    }

    return false;
}

// Helper function to determine if a string represents a register
static bool isRegister(const char *str)
{
    // Check for numeric registers x0 - x31
    if (str[0] == 'x' && isdigit(str[1]))
    {
        if (str[2] == '\0' || (isdigit(str[2]) && str[3] == '\0'))
        {
            return true;
        }
    }

    // Check for ABI names
    const char *ABI_names[] = {
        "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
        "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7",
        "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11",
        "t3", "t4", "t5", "t6"};
    int abi_names_count = sizeof(ABI_names) / sizeof(ABI_names[0]);

    for (int i = 0; i < abi_names_count; ++i)
    {
        if (strcmp(str, ABI_names[i]) == 0) { return true; }
    }

    return false;
}

// Helper function to determine if a string represents an immediate value
static bool isImmediate(const char *str)
{
    if (str == NULL || *str == '\0') { return false; }

    // Check if the first character is a minus sign; if so, start checking digits from the second character
    int start_idx = (str[0] == '-') ? 1 : 0;

    if (str[start_idx] == '\0') { return false; }

    for (int i = start_idx; str[i] != '\0'; i++)
    {
        // Found a non-digit character, so it's not a valid immediate
        if (!isdigit(str[i])) { return false; }
    }

    return true;
}


Token *tokenize(char *line)
{
    Token *tokens = malloc(sizeof(Token) * 10); // Simplification: assume no more than 10 tokens per line
    if (!tokens)
    {
        perror("Failed to allocate tokens");
        exit(EXIT_FAILURE);
    }

    int tokenCount = 0;
    char *tokenStr = strtok(line, " ,\n");
    while (tokenStr != NULL && tokenCount < 10)
    {
        if (isInstruction(tokenStr))
        {
            tokens[tokenCount].type = TOKEN_INSTRUCTION;
        }
        else if (isRegister(tokenStr))
        {
            tokens[tokenCount].type = TOKEN_REGISTER;
        }
        else if (isImmediate(tokenStr))
        {
            tokens[tokenCount].type = TOKEN_IMMEDIATE;
        }
        else
        {
            tokens[tokenCount].type = TOKEN_UNKNOWN;
        }
        strncpy(tokens[tokenCount].text, tokenStr, sizeof(tokens[tokenCount].text) - 1);
        tokens[tokenCount].text[sizeof(tokens[tokenCount].text) - 1] = '\0'; // Ensure null-termination

        tokenCount++;
        tokenStr = strtok(NULL, " ,\n");
    }

    // Resize the tokens array to the actual number of tokens found
    tokens = realloc(tokens, sizeof(Token) * tokenCount);
    if (!tokens)
    {
        perror("Failed to resize tokens");
        exit(EXIT_FAILURE);
    }

    return tokens;
}


/* Store code into file_ under fixed format */
void dump_code(FILE *file_, uint32_t code) { fprintf(file_, "0x%.8X\n", code); }

/* Output error information to file_ */
void dump_error_information(FILE *file_)
{
    fprintf(file_, "Assembling Error\n");
}
