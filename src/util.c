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
    if (str == NULL || *str == '\0') { return false; }

    for (size_t i = 0; i < sizeof(INST) / sizeof(INST[0]); i++)
    {
        if (strcmp(str, INST[i]) == 0)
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
    if (str == NULL || *str == '\0') { return false; }

    // Check for numeric registers x0 - x31
    if (str[0] == 'x' && isdigit(str[1]))
    {
        if (str[2] == '\0' || (isdigit(str[2]) && str[3] == '\0'))
        {
            return true;
        }
    }

    // Check for ABI names
    int abi_names_count = sizeof(ABI) / sizeof(ABI[0]);

    for (int i = 0; i < abi_names_count; ++i)
    {
        if (strcmp(str, ABI[i]) == 0) { return true; }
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
 * @return Returns true if the string represents a valid offset addressing, false otherwise.
 */
static bool isAddressing(const char *str)
{
    if (str == NULL || *str == '\0') { return false; }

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
    char offset_str[16];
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
    if (!toks || !line)
    {
        perror("Null input in `tokenize`");
        exit(EXIT_FAILURE);
    }

    int tok_count = 0;
    char delim[] = " ,\n";
    char *tok_str = strtok(line, delim);
    Token tok_temp;
    while (tok_str != NULL)
    {
        if (tok_count == 4) { return -1; } // Too many tokens.

        strncpy(tok_temp.text, tok_str, sizeof(tok_temp.text) - 1);
        tok_temp.text[sizeof(tok_temp.text) - 1] = '\0'; // Ensure null-termination
        tok_temp.type = determine_token_type(tok_temp);

        if (tok_temp.type == TOKEN_UNKNOWN) { return -1; } // Unknown Token detected.

        toks[tok_count] = tok_temp;

        tok_count++;
        tok_str = strtok(NULL, delim);
    }

    return tok_count;
}

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Tokenization Utility Functions


// Begin Parsing Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#define BEQZ 0
#define BNEZ 1
#define J 2
#define JR 3
#define LI 4
#define MV 5

static void parseRegister(Token *reg_tok, ASTNode *reg_node)
{
    if (*(reg_tok->text) == '\0') { return; }
    if (reg_tok->type != TOKEN_REGISTER) { return; }

    reg_node->left = NULL;
    reg_node->mid = NULL;
    reg_node->right = NULL;

    if (reg_tok->text[0] == 'x' && isdigit(reg_tok->text[1]))
    {
        int reg_num = atoi(reg_tok->text + 1);
        if (reg_num >= 0 && reg_num <= 31)
        {
            sprintf(reg_node->value, "%d", reg_num);
        }
    }

    // Conversion for ABI names
    int abi_names_count = sizeof(ABI) / sizeof(ABI[0]);

    for (int i = 0; i < abi_names_count; ++i)
    {
        if (strcmp(reg_tok->text, ABI[i]) == 0)
        {
            sprintf(reg_node->value, "%d", i);
            return;
        }
    }
}

static void parseAddressing(Token *addr_tok, ASTNode *addr_node)
{
    if (*(addr_tok->text) == '\0') { return; }
    if (addr_tok->type != TOKEN_ADDRESSING) { return; }

    addr_node->left = NULL;
    addr_node->type = NODE_ADDRESSING;

    // Extract the offset and the reg, put them into the node l_s and r_s
    addr_node->right = (ASTNode *) calloc(1, sizeof(ASTNode));
    addr_node->mid = (ASTNode *) calloc(1, sizeof(ASTNode));
    if (!addr_node->right || !addr_node->mid)
    {
        perror("Memory allocation failed in `parseAddressing`\n");
        exit(EXIT_FAILURE);
    }
    addr_node->mid->type = NODE_IMMEDIATE;
    addr_node->right->type = NODE_REGISTER;

    const char *l_paren = strchr(addr_tok->text, '(');
    const char *r_paren = strchr(addr_tok->text, ')');
    strcpy(addr_node->mid->value, addr_tok->text);
    strcpy(addr_node->right->value, l_paren + 1);
}

static void parseImmediate(Token *imm_tok, ASTNode *imm_node)
{
    if (*(imm_tok->text) == '\0') { return; }
    if (imm_tok->type != TOKEN_IMMEDIATE) { return; }

    imm_node->left = NULL;
    imm_node->mid = NULL;
    imm_node->right = NULL;
    imm_node->type = NODE_IMMEDIATE;
    strcpy(imm_node->value, imm_tok->text);
}

static void parseToken(Token *tok, ASTNode *node)
{
    if (tok->type == TOKEN_REGISTER)
    {
        parseRegister(tok, node);
    }
    else if (tok->type == TOKEN_IMMEDIATE)
    {
        parseImmediate(tok, node);
    }
    else if (tok->type == TOKEN_ADDRESSING)
    {
        parseAddressing(tok, node);
    }
}

static bool isPseudoInstruction(const char *inst)
{
    if (inst == NULL || *inst == '\0') { return false; }

    for (size_t i = 0; i < sizeof(PSEUDO_INST) / sizeof(PSEUDO_INST[0]); i++)
    {
        if (strcmp(inst, PSEUDO_INST[i]) == 0)
        {
            return true;
        }
    }

    return false;
}

static void expandPseudoInstruction(ASTNode *expanding_inst)
{
    if (expanding_inst == NULL) { return; }
    if (expanding_inst->type != NODE_INSTRUCTION) { return; }

    size_t idx;
    for (idx = 0; idx < sizeof(PSEUDO_INST) / sizeof(PSEUDO_INST[0]); idx++)
    {
        if (strcmp(expanding_inst->value, PSEUDO_INST[idx]) == 0)
        {
            break;
        }
    }


    switch (idx)
    {
        case BEQZ:
        {
            strcpy(expanding_inst->value, "beq");

            expanding_inst->right = expanding_inst->mid;
            expanding_inst->mid = expanding_inst->left;

            ASTNode *new_zero_reg = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_zero_reg) { exit(EXIT_FAILURE); }
            strcpy(new_zero_reg->value, "x0");
            new_zero_reg->type = NODE_REGISTER;
            expanding_inst->left = new_zero_reg;

            break;
        }
        case BNEZ:
        {
            strcpy(expanding_inst->value, "bne");

            expanding_inst->right = expanding_inst->mid;
            expanding_inst->mid = expanding_inst->left;

            ASTNode *new_zero_reg = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_zero_reg) { exit(EXIT_FAILURE); }
            strcpy(new_zero_reg->value, "x0");
            new_zero_reg->type = NODE_REGISTER;
            expanding_inst->left = new_zero_reg;

            break;
        }
        case J:
        {
            strcpy(expanding_inst->value, "jal");

            expanding_inst->mid = expanding_inst->left;

            ASTNode *new_ra_reg = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_ra_reg) { exit(EXIT_FAILURE); }
            new_ra_reg->type = NODE_REGISTER;
            strcpy(new_ra_reg->value, "x1");
            expanding_inst->left = new_ra_reg;

            break;
        }
        case JR:
        {
            strcpy(expanding_inst->value, "jalr");

            expanding_inst->mid = expanding_inst->left;

            ASTNode *new_ra_reg = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_ra_reg) { exit(EXIT_FAILURE); }
            strcpy(new_ra_reg->value, "x1");
            new_ra_reg->type = NODE_REGISTER;
            expanding_inst->left = new_ra_reg;

            ASTNode *new_zero_imme = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_zero_imme) { exit(EXIT_FAILURE); }
            strcpy(new_zero_imme->value, "0");
            new_zero_imme->type = NODE_IMMEDIATE;
            expanding_inst->mid = new_zero_imme;

            break;
        }
        case LI:
        { // Fisrt determine if the immediate need to be split
            uint32_t imm = atoi(expanding_inst->mid->value);
            uint32_t upper_imm = imm >> 12;
            uint32_t lower_imm = imm & 0xFFF;
            if (upper_imm == 0)
            {
                // No need to split
                strcpy(expanding_inst->value, "addi");
                expanding_inst->right = expanding_inst->mid;
                expanding_inst->mid = expanding_inst->left;
            }
            else
            {
                // Need to split
                strcpy(expanding_inst->value, "lui");

                ASTNode *new_mid = (ASTNode *) calloc(1, sizeof(ASTNode));
                if (!new_mid) { exit(EXIT_FAILURE); }
                sprintf(new_mid->value, "%d", upper_imm);
                new_mid->type = NODE_REGISTER;
                expanding_inst->mid = new_mid;


                ASTNode *new_imme = (ASTNode *) calloc(1, sizeof(ASTNode));
                if (!new_imme) { exit(EXIT_FAILURE); }
                sprintf(new_imme->value, "%d", lower_imm);
                new_imme->type = NODE_IMMEDIATE;

                ASTNode *new_inst = (ASTNode *) calloc(1, sizeof(ASTNode));
                if (!new_inst) { exit(EXIT_FAILURE); }
                strcpy(new_inst->value, "addi");
                new_inst->type = NODE_INSTRUCTION;
                new_inst->left = expanding_inst->left;
                new_inst->mid = expanding_inst->left;
                new_inst->right = new_imme;

                expanding_inst->relay = new_inst;
            }
            break;
        }
        case MV:
        {
            strcpy(expanding_inst->value, "addi");

            expanding_inst->right = expanding_inst->mid;

            ASTNode *new_zero_imme = (ASTNode *) calloc(1, sizeof(ASTNode));
            if (!new_zero_imme) { exit(EXIT_FAILURE); }
            strcpy(new_zero_imme->value, "0");
            new_zero_imme->type = NODE_IMMEDIATE;
            expanding_inst->mid = new_zero_imme;

            break;
        }
        default:
            break;
    }
}

static bool syntax_check(Token *tokens)
{
    return (bool) tokens;
}

int parse(Token *tokens, ASTNode *ast_root)
{
    // Check the size of tokens
    tokens = (Token *) realloc(tokens, sizeof(Token) * 4);
    if (!tokens)
    {
        perror("Tokens size check failed in `parse`\n");
        exit(EXIT_FAILURE);
    }

    if (syntax_check(tokens) == false) { return -1; }

    // Copy the instruction into the root node value
    strncpy(ast_root->value, tokens[0].text, sizeof(ast_root->value) - 1);

    // Pointing to the first node inside the struct
    ASTNode **tricky_ptr = ast_root + sizeof(NodeType) + sizeof(char) * 16;

    // Parse the rest of the tokens into AST Nodes
    for (size_t i = 1; i < 4 && tokens[i].type != TOKEN_UNKNOWN; i++)
    {
        *tricky_ptr = (ASTNode *) calloc(1, sizeof(ASTNode));
        parseToken(&tokens[i], *tricky_ptr);
        tricky_ptr += sizeof(ASTNode);
    }

    if (isPseudoInstruction(tokens[0].text))
    {
        expandPseudoInstruction(ast_root);
    }

    return 0;
}

void freeAST(ASTNode **node)
{
    if (node == NULL)
        return;

    // Recursively free the child nodes
    freeAST(&(*node)->left);
    freeAST(&(*node)->mid);
    freeAST(&(*node)->right);
    freeAST(&(*node)->relay);

    // Free the current node
    free(*node);
    node = NULL;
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
