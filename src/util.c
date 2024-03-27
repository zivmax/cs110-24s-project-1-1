#include "../inc/util.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Begin Tokenization Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

/**
 * Checks if a given string is a valid instruction.
 *
 * @param str The string to check.
 * @return true if the string is a valid instruction, false otherwise.
 */
static bool isInstruction(const char *str)
{
    // Example check for a very limited set of instructions
    const char *instructions[] = {
        "add", "mul", "sub", "sll", "mulh", "slt", "sltu", "xor", "div", "srl", "sra", "or", "rem", "and",
        "lb", "lh", "lw", "lbu", "lhu", "addi", "slli", "slti", "sltiu", "xori", "srli", "srai", "ori",
        "andi", "jalr", "ecall", "sb", "sh", "sw", "beq", "bne", "blt", "bge", "bltu", "bgeu", "auipc",
        "lui", "jal", "beqz", "bnez", "j", "jr", "li", "mv"};

    for (size_t i = 0; i < sizeof(instructions) / sizeof(instructions[0]); i++)
    {
        if (strcmp(str, instructions[i]) == 0)
        {
            return true;
        }
    }

    return false;
}

/**
 * Checks if a given string represents a valid register.
 * 
 * @param str The string to check.
 * @return True if the string represents a valid register, false otherwise.
 */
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

/**
 * Checks if a given string represents an immediate value.
 *
 * @param str The string to check.
 * @return true if the string represents an immediate value, false otherwise.
 */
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

/**
 * Checks if the given string represents an addressing mode.
 *
 * @param str The string to be checked.
 * @return Returns true if the string represents a valid addressing mode, false otherwise.
 */
static bool isAddressing(const char *str)
{
    // Function implementation...
}
static bool isAddressing(const char *str)
{
    const char *l_paren = strchr(str, '(');
    const char *r_paren = strchr(str, ')');

    // Check if both parentheses are present and correctly placed
    if (!l_paren || !r_paren || l_paren >= r_paren)
    {
        return false;
    }

    // Check if there's nothing after the closing parenthesis
    if (*(r_paren + 1) != '\0')
    {
        return false;
    }

    // Extract the offset part for checking if it's a valid immediate
    char offset_str[64];
    size_t offset_len = l_paren - str;
    if (offset_len >= sizeof(offset_str))
    {
        return false; // Offset string is too long
    }
    strncpy(offset_str, str, offset_len);
    offset_str[offset_len] = '\0'; // Null-terminate the extracted offset string

    // Extract the register name part for checking if it's valid
    char reg_name[5];
    const char *reg_start = l_paren + 1;
    size_t reg_name_len = r_paren - reg_start;
    if (reg_name_len >= sizeof(reg_name))
    {
        return false; // Register name is too long
    }
    strncpy(reg_name, reg_start, reg_name_len);
    reg_name[reg_name_len] = '\0'; // Null-terminate the extracted register name

    return isImmediate(offset_str) && isRegister(reg_name);
}

/**
 * Determines the token type based on the given token.
 *
 * @param tok The token to determine the type for.
 * @return The TokenType of the given token.
 */
static TokenType determine_token_type(Token tok)
{
    if (isInstruction(tok.text))
    {
        return TOKEN_INSTRUCTION;
    }
    else if (isRegister(tok.text))
    {
        return TOKEN_REGISTER;
    }
    else if (isImmediate(tok.text))
    {
        return TOKEN_IMMEDIATE;
    }
    else if (isAddressing(tok.text))
    {
        return TOKEN_ADDRESSING;
    }
    else
    {
        return TOKEN_UNKNOWN;
    }
}


int tokenize(char *line, Token *toks)
{
    if (!toks)
    {
        perror("Failed to allocate tokens");
        exit(EXIT_FAILURE);
    }

    int tok_count = 0;
    char delim[] = " ,\n";
    char *tok_str = strtok(line, delim);
    Token tok_temp;
    while (tok_str != NULL)
    {
        if (tok_count == 4)
        {
            return -1; // Too many tokens
        }
        else
        {
            tok_count++;
        }

        strncpy(tok_temp.text, tok_str, sizeof(tok_temp.text) - 1);
        tok_temp.text[sizeof(tok_temp.text) - 1] = '\0'; // Ensure null-termination
        tok_temp.type = determine_token_type(tok_temp);
        toks[tok_count] = tok_temp;

        tok_str = strtok(NULL, delim);
    }

    // Resize the tokens array to the actual number of tokens found
    toks = realloc(toks, sizeof(Token) * tok_count);
    if (!toks)
    {
        perror("Failed to resize tokens");
        exit(EXIT_FAILURE);
    }

    return tok_count;
}

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Tokenization Utility Functions


// Begin Parsing Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
ASTNode *parse(Token *tokens)
{
    
}

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Parsing Utility Functions


// Begin Printing Utility Functions (!!!DON'T TOUCH!!!)
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

/* Store code into file_ under fixed format */
void dump_code(FILE *file_, uint32_t code) { fprintf(file_, "0x%.8X\n", code); }

/* Output error information to file_ */
void dump_error_information(FILE *file_)
{
    fprintf(file_, "Assembling Error\n");
}

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Printing Utility Functions (!!!DON'T TOUCH!!!)