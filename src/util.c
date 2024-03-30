#include "../inc/util.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Begin Memory Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
/**
 * Frees the children of an ASTNode.
 *
 * This function frees the memory allocated for the children of the given ASTNode.
 * It iterates through the first four children of the node and calls the `freeAST` function
 * to free each child if it is not NULL.
 *
 * @param node The ASTNode whose children need to be freed.
 */
void freeNodeChildren(ASTNode *node)
{
    if (node == NULL) { return; }

    ASTNode **tricky_ptr = &(node->fir);
    for (size_t i = 0; i < 4; ++i)
    {
        if (tricky_ptr[i] != NULL) { freeAST(&tricky_ptr[i]); }
    }
}

/**
 * Frees the memory allocated for an Abstract Syntax Tree (AST) node and its child nodes.
 *
 * @param node The pointer to the ASTNode to free.
 */
void freeAST(ASTNode **node)
{
    if (node == NULL) { return; }

    // Free the children of the current node
    freeNodeChildren(*node);

    // Free the current node
    free(*node);
    *node = NULL;
}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Memory Utility Functions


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

    for (size_t i = 0; i < sizeof(INST) / sizeof(INST[0]); ++i)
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

    for (int i = start_idx; str[i] != '\0'; ++i)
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
    if (isInstruction(tok.text)) { return TOKEN_INST; }
    else if (isRegister(tok.text)) { return TOKEN_REG; }
    else if (isImmediate(tok.text)) { return TOKEN_IMME; }
    else if (isAddressing(tok.text)) { return TOKEN_ADDR; }
    else { return TOKEN_UNKNOWN; }
}


/**
 * Tokenizes a given line of text and stores the tokens in an array of Token structures.
 *
 * @param line The line of text to be tokenized.
 * @param toks The array of Token structures to store the tokens.
 * @return The number of tokens found in the line.
 */
size_t tokenize(char *line, Token *toks)
{
    if (!toks || !line)
    {
        perror("Null input in `tokenize`");
        exit(EXIT_FAILURE);
    }

    size_t tok_count = 0;
    char delim[] = " ,\n";
    char *tok_str = strtok(line, delim);
    Token tok_temp;
    while (tok_str != NULL)
    {
        if (tok_count == 4) { return 0; } // Too many tokens.

        strncpy(tok_temp.text, tok_str, sizeof(tok_temp.text) - 1);
        tok_temp.text[sizeof(tok_temp.text) - 1] = '\0'; // Ensure null-termination
        tok_temp.type = determine_token_type(tok_temp);

        if (tok_temp.type == TOKEN_UNKNOWN) { return 0; } // Unknown Token detected.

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
/**
 * Parses the instruction token and populates the instruction node.
 *
 * @param inst_tok The instruction token to parse.
 * @param inst_node The instruction node to populate.
 */
static void parseInstruction(Token *inst_tok, ASTNode *inst_node)
{
    if (*(inst_tok->text) == '\0') { exit(EXIT_FAILURE); }
    if (inst_tok->type != TOKEN_INST) { exit(EXIT_FAILURE); }

    inst_node->type = NODE_INST;
    inst_node->fir = NULL;
    inst_node->sec = NULL;
    inst_node->thi = NULL;
    inst_node->relay = NULL;

    strcpy(inst_node->value, inst_tok->text);

    // Determine the instruction ID number
    size_t compare_count = 0;
    while (strcmp(inst_node->value, INST[compare_count]) != 0)
    {
        compare_count++;
    }

    // Determine the instruction type by range of ID
    inst_node->type = (compare_count <= AND)     ? NODE_INST_R
                      : (compare_count <= ECALL) ? NODE_INST_I
                      : (compare_count <= SW)    ? NODE_INST_S
                      : (compare_count <= AUIPC) ? NODE_INST_SB
                      : (compare_count <= LUI)   ? NODE_INST_U
                      : (compare_count <= JAL)   ? NODE_INST_UJ
                                                 : NODE_INST_PSEUDO;
}

/**
 * Parses a register token and assigns the corresponding register number ID to the register node.
 *
 * @param reg_tok The register token to be parsed.
 * @param reg_node The register node to store the parsed value.
 */
static void parseRegister(Token *reg_tok, ASTNode *reg_node)
{
    // Check if the register token is empty
    if (*(reg_tok->text) == '\0') { exit(EXIT_FAILURE); }

    // Check if the token type is a register
    if (reg_tok->type != TOKEN_REG) { exit(EXIT_FAILURE); }

    // Set the register node type to NODE_REG
    reg_node->type = NODE_REG;
    reg_node->fir = NULL;
    reg_node->sec = NULL;
    reg_node->thi = NULL;

    // Check if the register token is in the format 'xN' where N is a digit
    if (reg_tok->text[0] == 'x' && isdigit(reg_tok->text[1]))
    {
        // Convert the digit after 'x' to an integer
        int reg_num = atoi(reg_tok->text + 1);

        // Check if the register number is within the valid range (0-31)
        if (reg_num >= 0 && reg_num <= 31)
        {
            // Store the register number as a string in the register node value
            sprintf(reg_node->value, "%d", reg_num);
        }
    }

    // Conversion for ABI names
    int abi_names_count = sizeof(ABI) / sizeof(ABI[0]);

    // Iterate through the ABI names array
    for (int i = 0; i < abi_names_count; ++i)
    {
        // Check if the register token matches an ABI name
        if (strcmp(reg_tok->text, ABI[i]) == 0)
        {
            // Store the ABI index as a string in the register node value
            sprintf(reg_node->value, "%d", i);
            return;
        }
    }
}

/**
 * Parses the immediate token and assigns the corresponding value to the immediate node.
 *
 * @param imm_tok The immediate token to be parsed.
 * @param imm_node The immediate node to store the parsed value.
 */
static void parseImmediate(Token *imm_tok, ASTNode *imm_node)
{
    if (*(imm_tok->text) == '\0') { exit(EXIT_FAILURE); }
    if (imm_tok->type != TOKEN_IMME) { exit(EXIT_FAILURE); }

    imm_node->type = NODE_IMME;
    imm_node->fir = NULL;
    imm_node->sec = NULL;
    imm_node->thi = NULL;
    strcpy(imm_node->value, imm_tok->text);
}

/**
 * Parses the addressing token and creates an ASTNode for the addressing operation.
 *
 * @param addr_tok The addressing token to be parsed.
 * @param addr_node The ASTNode to store the parsed addressing information.
 */
static void parseAddressing(Token *addr_tok, ASTNode *addr_node)
{
    if (*(addr_tok->text) == '\0') { exit(EXIT_FAILURE); }
    if (addr_tok->type != TOKEN_ADDR) { exit(EXIT_FAILURE); }

    addr_node->type = NODE_ADDR;
    addr_node->thi = NULL;

    // Extract the offset and the reg, put them into the node fir and sec
    addr_node->fir = (ASTNode *) calloc(1, sizeof(ASTNode));
    addr_node->sec = (ASTNode *) calloc(1, sizeof(ASTNode));

    Token *imme_tok = (Token *) calloc(1, sizeof(Token));
    Token *reg_tok = (Token *) calloc(1, sizeof(Token));

    imme_tok->type = TOKEN_IMME;
    reg_tok->type = TOKEN_REG;
    strcpy(imme_tok->text, strtok(addr_tok->text, "()"));
    strcpy(reg_tok->text, strtok(NULL, "()"));

    parseImmediate(imme_tok, addr_node->fir);
    parseRegister(reg_tok, addr_node->sec);

    free(imme_tok);
    free(reg_tok);
}

/**
 * Parses a token and assigns the corresponding ASTNode to it.
 *
 * @param tok The token to be parsed.
 * @param node The ASTNode to assign the parsed token to.
 */
static void parseToken(Token *tok, ASTNode *node)
{
    if (tok->type == TOKEN_REG) { parseRegister(tok, node); }
    else if (tok->type == TOKEN_IMME) { parseImmediate(tok, node); }
    else if (tok->type == TOKEN_ADDR) { parseAddressing(tok, node); }
    else if (tok->type == TOKEN_INST) { parseInstruction(tok, node); }
}

/**
 * Expands a pseudo instruction into its corresponding assembly instructions.
 *
 * @param expanding_inst The ASTNode representing the pseudo instruction to expand.
 */
static void expandPseudoInstruction(ASTNode *expanding_inst)
{
    if (expanding_inst == NULL) { exit(EXIT_FAILURE); }
    if (expanding_inst->type != NODE_INST_PSEUDO) { exit(EXIT_FAILURE); }

    size_t count;
    size_t total_inst_amount = sizeof(INST) / sizeof(INST[0]);
    size_t pseudo_amount = sizeof(PSEUDO_INST) / sizeof(PSEUDO_INST[0]);
    for (count = 0; count < pseudo_amount; ++count)
    {
        if (strcmp(expanding_inst->value, INST[total_inst_amount - count - 1]) == 0)
        {
            break;
        }
    }

    char expanded_inst[64];
    Token *tokens = (Token *) calloc(4, sizeof(Token));

    switch (total_inst_amount - count - 1)
    {
        case BEQZ:
        {
            sprintf(expanded_inst, "beq x%s, x0, %s", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(expanded_inst, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case BNEZ:
        {
            sprintf(expanded_inst, "bne x%s, x0, %s", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(expanded_inst, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case J:
        {
            sprintf(expanded_inst, "jal ra %s", expanding_inst->fir->value);
            freeNodeChildren(expanding_inst);
            tokenize(expanded_inst, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case JR:
        {
            sprintf(expanded_inst, "jalr ra x%s 0", expanding_inst->fir->value);
            freeNodeChildren(expanding_inst);
            tokenize(expanded_inst, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case LI:
        {
            uint32_t imm = atoi(expanding_inst->sec->value);
            uint32_t upper_imm = imm >> 12;
            uint32_t lower_imm = imm & 0xFFF;
            if (upper_imm == 0)
            {
                sprintf(expanded_inst, "addi x%s, x%s, %d", expanding_inst->fir->value, expanding_inst->fir->value, lower_imm);
                freeNodeChildren(expanding_inst);
                tokenize(expanded_inst, tokens);
                parse(tokens, expanding_inst);
            }
            else
            {
                sprintf(expanded_inst, "lui x%s, %d", expanding_inst->fir->value, upper_imm);
                tokenize(expanded_inst, tokens);
                parse(tokens, expanding_inst);

                ASTNode *new_inst = (ASTNode *) calloc(1, sizeof(ASTNode));
                sprintf(expanded_inst, "addi x%s, x%s, %d", expanding_inst->fir->value, expanding_inst->fir->value, lower_imm);
                freeNodeChildren(expanding_inst);
                tokenize(expanded_inst, tokens);
                parse(tokens, new_inst);
                expanding_inst->relay = new_inst;
            }
            break;
        }
        case MV:
        {
            sprintf(expanded_inst, "addi x%s, x%s, 0", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(expanded_inst, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        default:
            break;
    }
    free(tokens);
}

/**
 * Checks the syntax of an ASTNode representing an instruction.
 *
 * @param inst_ast The ASTNode representing the instruction.
 * @return True if the syntax is valid, false otherwise.
 */
static bool syntaxCheck(ASTNode *inst_ast)
{
    if (inst_ast == NULL) { exit(EXIT_FAILURE); }

    switch (inst_ast->type)
    {
        case NODE_INST_R:
        case NODE_INST_SB:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL || inst_ast->thi == NULL) { return false; }
            break;
        }
        case NODE_INST_I:
        case NODE_INST_S:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL) { return false; }
            if (inst_ast->sec->type != NODE_ADDR && inst_ast->thi == NULL) { return false; }
            break;
        }
        case NODE_INST_U:
        case NODE_INST_UJ:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL) { return false; }
            break;
        }
        default:
            return false;
    }

    return true;
}

/**
 * Parses the given tokens into an Abstract Syntax Tree (AST) representation of an instruction.
 *
 * @param tokens The array of tokens to parse.
 * @param inst_ast The ASTNode representing the instruction.
 * @return 0 if successful, -1 otherwise.
 */
size_t parse(Token *tokens, ASTNode *inst_ast)
{
    // Copy the instruction into the root node value
    parseInstruction(&tokens[0], inst_ast);

    // Pointing to the first node inside the struct
    ASTNode **tricky_ptr = &(inst_ast->fir);

    // Parse the rest of the tokens into AST Nodes
    for (size_t i = 0; i < 3 && tokens[i].type != TOKEN_UNKNOWN; ++i)
    {
        tricky_ptr[i] = (ASTNode *) calloc(1, sizeof(ASTNode));
        parseToken(&tokens[i + 1], tricky_ptr[i]);
    }

    if (inst_ast->type == NODE_INST_PSEUDO)
    {
        expandPseudoInstruction(inst_ast);
    }
    return (size_t) syntaxCheck(inst_ast);
}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Parsing Utility Functions


// Begin Encoding Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
static size_t encodeAST(ASTNode *ast_root, machineCode **codes, size_t code_count)
{
    if (ast_root == NULL) { exit(EXIT_FAILURE); }

    *codes = (machineCode *) realloc(*codes, (code_count + 1) * sizeof(machineCode));
    switch (ast_root->type)
    {
        case NODE_INST_R:
        {
            *codes[code_count] = encode_R(ast_root);
            break;
        }
        case NODE_INST_I:
        {
            *codes[code_count] = encode_I(ast_root);
            break;
        }
        case NODE_INST_S:
        {
            *codes[code_count] = encode_S(ast_root);
            break;
        }
        case NODE_INST_SB:
        {
            *codes[code_count] = encode_SB(ast_root);
            break;
        }
        case NODE_INST_U:
        {
            *codes[code_count] = encode_U(ast_root);
            break;
        }
        case NODE_INST_UJ:
        {
            *codes[code_count] = encode_UJ(ast_root);
            break;
        }
        default:
            break;
    }
    code_count++;

    if (ast_root->relay != NULL)
    {
        code_count = encodeAST(ast_root->relay, codes, code_count);
    }

    return code_count;
}

size_t encode(ASTNode *ast_root, machineCode **codes) { return encodeAST(ast_root, codes, 0); }
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Encoding Utility Functions


// Begin Printing Utility Functions (!!!DON'T TOUCH!!!)
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
/**
 * Writes the hexadecimal representation of the given code to the specified file.
 *
 * @param file_ The file to write the code to.
 * @param code The code to be written.
 */
void dump_code(FILE *file_, uint32_t code) { fprintf(file_, "0x%.8X\n", code); }

/**
 * Writes an error message indicating an assembling error to the specified file.
 *
 * @param file_ The file to write the error message to.
 */
void dump_error_information(FILE *file_) { fprintf(file_, "Assembling Error\n"); }
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Printing Utility Functions (!!!DON'T TOUCH!!!)
