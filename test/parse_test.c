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
            printf("NODE_INSTRUCTION_R");
            break;
        case NODE_INSTRUCTION_I:
            printf("NODE_INSTRUCTION_I");
            break;
        case NODE_INSTRUCTION_S:
            printf("NODE_INSTRUCTION_S");
            break;
        case NODE_INSTRUCTION_SB:
            printf("NODE_INSTRUCTION_SB");
            break;
        case NODE_INSTRUCTION_U:
            printf("NODE_INSTRUCTION_U");
            break;
        case NODE_INSTRUCTION_UJ:
            printf("NODE_INSTRUCTION_UJ");
            break;
        case NODE_INSTRUCTION_PSEUDO:
            printf("NODE_INSTRUCTION_PSEUDO");
            break;
        case NODE_INSTRUCTION:
            printf("NODE_INSTRUCTION");
            break;
        case NODE_REGISTER:
            printf("NODE_REGISTER");
            break;
        case NODE_IMMEDIATE:
            printf("NODE_IMMEDIATE");
            break;
        case NODE_ADDRESSING:
            printf("NODE_ADDRESSING");
            break;
        default:
            printf("UNKNOWN_TYPE");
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

int main()
{
    FILE *file = fopen("test.S", "r");
    if (!file)
    {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[128];
    while (fgets(line, sizeof(line), file))
    {
        process_line(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}
