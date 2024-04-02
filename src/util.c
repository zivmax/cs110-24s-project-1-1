#include "../inc/util.h"
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
static const char *ABI[] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7",
    "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11",
    "t3", "t4", "t5", "t6"};

static const char *INST[] = {
    "add", "mul", "sub", "sll", "mulh", "slt", "sltu", "xor", "div", "srl", "divu", "sra", "or", "rem", "and",
    "lb", "lh", "lw", "lbu", "lhu", "addi", "slli", "slti", "sltiu", "xori", "srli", "srai", "ori",
    "andi", "jalr", "ecall", "sb", "sh", "sw", "beq", "bne", "blt", "bge", "bltu", "bgeu", "auipc",
    "lui", "jal", "beqz", "bnez", "j", "jr", "li", "mv"};

static const char *PSEUDO_INST[] = {
    "beqz", "bnez", "j", "jr", "li", "mv"};

// Begin Memory Utility Functions
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
/**
 * Frees the children of an ASTNode.
 *
 * This function frees the memory allocated for the children of the given ASTNode.
 * It iterates through the first four children of the node and calls the `free_AST` function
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
        if (tricky_ptr[i] != NULL) { free_AST(&tricky_ptr[i]); }
    }
}

void free_AST(ASTNode **node)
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
            if (atoi(&str[1]) <= 31) { return true; }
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
                      : (compare_count <= BGEU)  ? NODE_INST_SB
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
    if (reg_tok->type != TOKEN_REG) { exit(EXIT_FAILURE); }

    reg_node->type = NODE_REG;
    reg_node->fir = NULL;
    reg_node->sec = NULL;
    reg_node->thi = NULL;
    strcpy(reg_node->value, reg_tok->text);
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

    Token *temp_toks = (Token *) calloc(2, sizeof(Token)); // 0th: imme; 1th: reg;

    temp_toks[0].type = TOKEN_IMME;
    temp_toks[1].type = TOKEN_REG;
    strcpy(temp_toks[0].text, strtok(addr_tok->text, "()"));
    strcpy(temp_toks[1].text, strtok(NULL, "()"));

    parseImmediate(&temp_toks[0], addr_node->fir);
    parseRegister(&temp_toks[1], addr_node->sec);

    free(temp_toks);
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

    char temp_inst_str[64];
    Token *tokens = (Token *) calloc(4, sizeof(Token));

    switch (total_inst_amount - count - 1)
    {
        case BEQZ:
        {
            sprintf(temp_inst_str, "beq %s, x0, %s", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(temp_inst_str, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case BNEZ:
        {
            sprintf(temp_inst_str, "bne %s, x0, %s", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(temp_inst_str, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case J:
        {
            sprintf(temp_inst_str, "jal x0 %s", expanding_inst->fir->value);
            freeNodeChildren(expanding_inst);
            tokenize(temp_inst_str, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case JR:
        {
            sprintf(temp_inst_str, "jalr x0 %s 0", expanding_inst->fir->value);
            freeNodeChildren(expanding_inst);
            tokenize(temp_inst_str, tokens);
            parse(tokens, expanding_inst);
            break;
        }
        case LI:
        {
            uint32_t imm = atoi(expanding_inst->sec->value);
            uint32_t upper_imm = imm >> 12;
            uint32_t lower_imm = imm & 0xFFF;
            // Handle special case 2048
            if (upper_imm == 0 && lower_imm == 2048)
            {
                sprintf(temp_inst_str, "lui %s, 1", expanding_inst->fir->value);
                freeNodeChildren(expanding_inst);
                tokenize(temp_inst_str, tokens);
                parse(tokens, expanding_inst);

                ASTNode *new_inst = (ASTNode *) calloc(1, sizeof(ASTNode));
                sprintf(temp_inst_str, "addi %s, %s, -2048", expanding_inst->fir->value, expanding_inst->fir->value);
                tokenize(temp_inst_str, tokens);
                parse(tokens, new_inst);
                expanding_inst->relay = new_inst;
            }
            else if (upper_imm == 0)
            {
                sprintf(temp_inst_str, "addi %s, %s, %d", expanding_inst->fir->value, "zero", lower_imm);
                freeNodeChildren(expanding_inst);
                tokenize(temp_inst_str, tokens);
                parse(tokens, expanding_inst);
            }
            else
            {
                sprintf(temp_inst_str, "lui %s, %d", expanding_inst->fir->value, upper_imm);
                tokenize(temp_inst_str, tokens);
                freeNodeChildren(expanding_inst);
                parse(tokens, expanding_inst);

                ASTNode *new_inst = (ASTNode *) calloc(1, sizeof(ASTNode));
                sprintf(temp_inst_str, "addi %s, %s, %d", expanding_inst->fir->value, expanding_inst->fir->value, lower_imm);
                tokenize(temp_inst_str, tokens);
                parse(tokens, new_inst);
                expanding_inst->relay = new_inst;
            }
            break;
        }
        case MV:
        {
            sprintf(temp_inst_str, "addi %s, %s, 0", expanding_inst->fir->value, expanding_inst->sec->value);
            freeNodeChildren(expanding_inst);
            tokenize(temp_inst_str, tokens);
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
static bool syntaxCheck(const ASTNode *inst_ast)
{
    if (inst_ast == NULL) { exit(EXIT_FAILURE); }

    switch (inst_ast->type)
    {
        case NODE_INST_R:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL || inst_ast->thi == NULL) { return false; }
            else if (inst_ast->fir->type != NODE_REG || inst_ast->sec->type != NODE_REG || inst_ast->thi->type != NODE_REG)
            {
                return false;
            }
            break;
        }
        case NODE_INST_I:
        {
            if (strcmp(inst_ast->value, "ecall") == 0)
            {
                if (inst_ast->fir != NULL || inst_ast->sec != NULL || inst_ast->thi != NULL) { return false; }
            }
            else if (inst_ast->fir == NULL || inst_ast->sec == NULL) { return false; }
            else if (inst_ast->fir->type != NODE_REG && inst_ast->sec->type != NODE_ADDR)
            {
                return false;
            }
            else
            {
                if (inst_ast->sec->type == NODE_ADDR)
                {
                    if (inst_ast->thi != NULL) { return false; }
                }
                else if (inst_ast->sec->type == NODE_REG && inst_ast->thi->type != NODE_IMME)
                {
                    return false;
                }
            }
            break;
        }
        case NODE_INST_S:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL) { return false; }
            else if (inst_ast->sec->type != NODE_ADDR || inst_ast->thi != NULL)
            {
                return false;
            }
            break;
        }
        case NODE_INST_SB:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL || inst_ast->thi == NULL) { return false; }
            else if (inst_ast->fir->type != NODE_REG || inst_ast->sec->type != NODE_REG || inst_ast->thi->type != NODE_IMME)
            {
                return false;
            }
            break;
        }
        case NODE_INST_U:
        case NODE_INST_UJ:
        {
            if (inst_ast->fir == NULL || inst_ast->sec == NULL) { return false; }
            else if (inst_ast->sec->type != NODE_REG && inst_ast->sec->type != NODE_IMME && inst_ast->thi != NULL)
            {
                return false;
            }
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
    for (size_t i = 0; i < 3 && tokens[i + 1].type != TOKEN_UNKNOWN; ++i)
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
/**
 * Encodes a register based on the given ASTNode.
 *
 * @param reg_node The ASTNode representing the register.
 * @return The encoded register value.
 */
static uint16_t encodeRegister(const ASTNode *reg_node)
{
    if (reg_node == NULL || reg_node->type != NODE_REG) { exit(EXIT_FAILURE); }

    // Check if the register token is in the format 'xN' where N is a digit
    if (reg_node->value[0] == 'x' && isdigit(reg_node->value[1]))
    {
        // Convert the digit after 'x' to an integer
        return atoi(reg_node->value + 1);
    }

    // Conversion for ABI names
    size_t abi_names_count = sizeof(ABI) / sizeof(ABI[0]);

    // Iterate through the ABI names array
    for (size_t reg_num = 0; reg_num < abi_names_count; ++reg_num)
    {
        // Check if the register token matches an ABI name
        if (strcmp(reg_node->value, ABI[reg_num]) == 0)
        {
            return reg_num;
        }
    }

    return 32; // Invalid register
}

/**
 * Encodes the immediate value of an ASTNode into an integer.
 *
 * @param imme_node The ASTNode containing the immediate value.
 * @return The encoded immediate value as an integer.
 */
static int encodeImmediate(const ASTNode *imme_node)
{
    if (imme_node == NULL || imme_node->type != NODE_IMME) { exit(EXIT_FAILURE); }
    // Convert the value to an integer
    return atoi(imme_node->value);
}

/**
 * Checks if a given value is present in an array.
 *
 * @param array The array to search in.
 * @param size The size of the array.
 * @param value The value to search for.
 * @return true if the value is found in the array, false otherwise.
 */
static bool inArray(const size_t *array, size_t size, size_t value)
{
    for (size_t i = 0; i < size; i++)
    {
        if (array[i] == value) { return true; }
    }
    return false;
}

// static bool immeIsOverflow(const int imme, const size_t size)
// {
//     // First, check if the size is valid. If size is 32, no overflow is possible in a uint32_t.
//     if (size >= 32) { return false; }

//     // Create a mask for the bits we're interested in. For example, if size is 12,
//     // mask would be 0xFFFFF000, which covers the top 20 bits of a 32-bit integer.
//     uint32_t mask = ~((1UL << size) - 1);

//     if ((imme & (1UL << (size - 1))) == 0)
//     {
//         // For positive numbers, simply check if any bits beyond 'size' are set.
//         return (imme & mask) != 0;
//     }
//     else
//     {
//         // For negative numbers, we need to ensure all bits beyond 'size' are set,
//         // due to sign extension. If not, it's an overflow.
//         // We invert both the number and the mask to check if any bits are not set.
//         return (~imme & mask) != 0;
//     }
// }

static machineCode encode_R(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_R) { exit(EXIT_FAILURE); }

    size_t inst_inID = inst_ID - ADD;
    const uint16_t opcode = 0x33;

    uint16_t func3 = 0;
    uint16_t func7 = 0;
    size_t spliter[] = {RID(SLL), RID(SLT), RID(SLTU), RID(XOR), RID(SRL), RID(OR), RID(AND)}; // Defines the index of the first inst sharing same func3.
    for (size_t i = 1, j = 1; i <= inst_inID; i++, j++)
    {
        if (inArray(spliter, sizeof(spliter) / sizeof(spliter[0]), i))
        {
            func3 += 0x1;
            j = 0;
            func7 = 0;
        }
        else
        {
            func7 += (j == 1) ? 0x01 : (j == 2) ? 0x1f
                                                : 0;
        }
    }

    uint16_t rd = encodeRegister(inst_node->fir);
    uint16_t rs1 = encodeRegister(inst_node->sec);
    uint16_t rs2 = encodeRegister(inst_node->thi);

    return (func7 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;

    return encodeRegister(inst_node->fir);
}

static machineCode encode_I(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_I) { exit(EXIT_FAILURE); }

    size_t inst_inID = inst_ID - LB;
    // Determine the opcode by if the tree contains a ADDR node
    if (inst_ID == ECALL) { return 0x73; } // Handle special case "ecall"
    uint16_t opcode = (inst_node->sec->type == NODE_ADDR) ? 0x03 : 0x13;
    opcode = (inst_ID == JALR) ? 0x67 : opcode; // Handle special case "jalr"

    uint16_t func3 = 0;
    uint16_t func7 = (inst_ID == SRAI) ? 0x20 : 0;
    if (inst_ID < JALR)
    {
        for (size_t i = 1, j = 1; i <= inst_inID; i++, j++)
        {
            // `j` is the inner order sharing same opcode.
            if (i < 5) { func3 += (j == 3) ? 0x2 : 0x1; }
            else { func3 += (j == 6) ? 0x0 : 0x1; }
            if (i == 5)
            {
                func3 = 0x0;
                j = 0;
            }
        }
    }

    uint16_t rd = encodeRegister(inst_node->fir);
    uint16_t rs1 = 0;
    int imme = 0;
    if (opcode == 0x03)
    {
        rs1 = encodeRegister(inst_node->sec->sec);
        imme = encodeImmediate(inst_node->sec->fir);
    }
    else
    {
        rs1 = encodeRegister(inst_node->sec);
        imme = encodeImmediate(inst_node->thi);
    }
    bool is_shift_inst = (inst_ID == SLLI || inst_ID == SRLI || inst_ID == SRAI);
    if (is_shift_inst)
    {
        if (!(0 < imme || imme <= 31)) { return 0; }
    }
    else
    {
        if (!(-2048 <= imme && imme <= 2047)) { return 0; }
    }

    return (func7 << 25) | (imme << 20) | (rs1 << 15) | (func3 << 12) | (rd << 7) | opcode;
}

static machineCode encode_S(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_S) { exit(EXIT_FAILURE); }

    size_t inst_inID = inst_ID - SB;
    // Determine the opcode by if the tree contains a ADDR node
    uint16_t opcode = 0x23;

    uint16_t func3 = inst_inID;

    uint16_t rs2 = encodeRegister(inst_node->fir);
    uint16_t rs1 = encodeRegister(inst_node->sec->sec);
    int imme = encodeImmediate(inst_node->sec->fir);
    if (!(-2048 <= imme && imme <= 2047)) { return 0; }
    uint16_t imm_11_5 = (imme >> 5);
    uint16_t imm_4_0 = imme & 0x1F;

    return (imm_11_5 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (imm_4_0 << 7) | opcode;
}

static machineCode encode_SB(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_SB) { exit(EXIT_FAILURE); }

    size_t inst_inID = inst_ID - BEQ;
    // Determine the opcode by if the tree contains a ADDR node
    uint16_t opcode = 0x63;

    uint16_t func3 = 0;
    for (size_t i = 1; i <= inst_inID; i++)
    {
        func3 += (i == 2) ? 0x3 : 0x1;
    }

    uint16_t rs1 = encodeRegister(inst_node->fir);
    uint16_t rs2 = encodeRegister(inst_node->sec);
    int imme = encodeImmediate(inst_node->thi);
    if (!(-4096 <= imme && imme <= 4095)) { return 0; }
    uint16_t imm_12 = (imme >> 12);
    uint16_t imm_10_5 = (imme >> 5) & 0x3F;
    uint16_t imm_4_1 = (imme & (0xF << 1)) >> 1;
    uint16_t imm_11 = (imme >> 11) & 0x1;

    return (imm_12 << 31) | (imm_10_5 << 25) | (rs2 << 20) | (rs1 << 15) | (func3 << 12) | (imm_4_1 << 8) | (imm_11 << 7) | opcode;
}

static machineCode encode_U(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_U) { exit(EXIT_FAILURE); }

    size_t inst_inID = inst_ID - AUIPC;
    uint16_t opcode = (inst_inID == 0) ? 0x17 : 0x37;

    uint16_t rd = encodeRegister(inst_node->fir);
    int imme = encodeImmediate(inst_node->sec);
    if (!(0 <= imme && imme <= 1048575)) { return 0; }

    return (imme << 12) | (rd << 7) | opcode;
}

static machineCode encode_UJ(const ASTNode *inst_node, size_t inst_ID)
{
    if (inst_node == NULL || inst_node->type != NODE_INST_UJ) { exit(EXIT_FAILURE); }
    size_t inst_inID = inst_ID - JAL;
    uint16_t opcode = (inst_inID == 0) ? 0x6f : 0;

    uint16_t rd = encodeRegister(inst_node->fir);
    int imme = encodeImmediate(inst_node->sec);
    if (!(-1048575 <= imme && imme <= 1048575)) { return 0; }
    uint16_t imm_20 = (imme >> 20);
    uint16_t imm_10_1 = (imme >> 1) & 0x3FF;
    uint16_t imm_11 = (imme >> 11) & 0x1;
    uint16_t imm_19_12 = (imme >> 12) & 0xFF;

    return (imm_20 << 31) | (imm_10_1 << 21) | (imm_11 << 20) | (imm_19_12 << 12) | (rd << 7) | opcode;
}

static machineCode encodeInstruction(ASTNode *inst_node)
{
    if (inst_node == NULL) { exit(EXIT_FAILURE); }

    // Convert instruction into the corresponding ID
    size_t inst_ID;
    for (inst_ID = 0; inst_ID < sizeof(INST) / sizeof(INST[0]); ++inst_ID)
    {
        if (strcmp(inst_node->value, INST[inst_ID]) == 0)
        {
            break;
        }
    }

    machineCode code = 0;
    switch (inst_node->type)
    {
        case NODE_INST_R:
            code = encode_R(inst_node, inst_ID);
            break;
        case NODE_INST_I:
            code = encode_I(inst_node, inst_ID);
            break;
        case NODE_INST_S:
            code = encode_S(inst_node, inst_ID);
            break;
        case NODE_INST_SB:
            code = encode_SB(inst_node, inst_ID);
            break;
        case NODE_INST_U:
            code = encode_U(inst_node, inst_ID);
            break;
        case NODE_INST_UJ:
            code = encode_UJ(inst_node, inst_ID);
            break;
        default:
            break;
    }
    return code;
}

static size_t encodeAST(ASTNode *ast_root, machineCode **codes, size_t code_count)
{
    if (ast_root == NULL) { exit(EXIT_FAILURE); }

    *codes = (machineCode *) realloc(*codes, (code_count + 1) * sizeof(machineCode));

    (*codes)[code_count] = encodeInstruction(ast_root);
    if ((*codes)[code_count] == 0) { return 0; }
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


// Begin Printing Utility Functions                         (!!! DON'T TOUCH !!!)
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
void dump_code(FILE *file_, uint32_t code) { fprintf(file_, "0x%.8X\n", code); }
void dump_error_information(FILE *file_) { fprintf(file_, "Assembling Error\n"); }
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
// End Printing Utility Functions                           (!!! DON'T TOUCH !!!)
