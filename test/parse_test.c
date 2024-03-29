#include "../src/util.c" // Include your tokenizer implementation
#include <stdio.h>
#include <stdlib.h>

// Forward declaration of the print_node_type function
void print_node_type(NodeType type);

// Function to print the AST tree
void print_tree(ASTNode *node, int depth)
{
    if (node == NULL)
        return;

    // Print indentation based on the depth of the current node
    for (int i = 0; i < depth; i++)
    {
        printf("  ");
    }

    // Print the current node's type and value
    print_node_type(node->type);
    printf(": %s\n", node->value);

    // Recursively print child nodes, if they exist
    if (node->fir)
        print_tree(node->fir, depth + 1);
    if (node->sec)
        print_tree(node->sec, depth + 1);
    if (node->thi)
        print_tree(node->thi, depth + 1);
    if (node->relay)
        print_tree(node->relay, depth + 1);
}

// Helper function to print the node type as a string
void print_node_type(NodeType type)
{
    switch (type)
    {
        case NODE_INSTRUCTION_R:
            printf("INST_R");
            break;
        case NODE_INSTRUCTION_I:
            printf("INST_I");
            break;
        case NODE_INSTRUCTION_S:
            printf("INST_S");
            break;
        case NODE_INSTRUCTION_SB:
            printf("INST_SB");
            break;
        case NODE_INSTRUCTION_U:
            printf("INST_U");
            break;
        case NODE_INSTRUCTION_UJ:
            printf("INST_UJ");
            break;
        case NODE_INSTRUCTION_PSEUDO:
            printf("INST_PSEUDO");
            break;
        case NODE_INSTRUCTION:
            printf("INST");
            break;
        case NODE_REGISTER:
            printf("REG");
            break;
        case NODE_IMMEDIATE:
            printf("IMME");
            break;
        case NODE_ADDRESSING:
            printf("ADDR");
            break;
        default:
            printf("UNKNOWN");
            break;
    }
}


// Function to tokenize and print all tokens for a single line
void process_line(char *line)
{
    Token *tokens = (Token *) calloc(4, sizeof(Token));
    ASTNode *ast_root = (ASTNode *) calloc(1, sizeof(ASTNode));
    
    tokenize(line, tokens);
    parse(tokens, ast_root);
    
    print_tree(ast_root, 0);
    printf("\n");
    
    free(tokens);
    freeAST(&ast_root);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file)
    {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[128];
    while (fgets(line, sizeof(line), file))
    {
        printf("\nINPUT: %s\n", line);
        process_line(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}