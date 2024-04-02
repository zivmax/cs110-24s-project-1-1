#include "../src/util.c" // Include your tokenizer implementation
#include <stdio.h>
#include <stdlib.h>

// Function to print a single token
void print_token(const Token *token)
{
    const char *type_strings[] = {
        "UNKNOWN",
        "INS",
        "REG",
        "IMME",
        "ADDR",
    };

    if (token->type < 0 || token->type > TOKEN_ADDR)
    {
        printf("Invalid token type\t");
        return;
    }

    printf("|Type: %s, Text: %s\t|\t", type_strings[token->type], token->text);
}

// Function to tokenize and print all tokens for a single line
void process_line(char *line)
{
    Token *tokens = (Token *) calloc(4, sizeof(Token));
    int tok_count = tokenize(line, tokens);

    if (tok_count != 0)
    {
        for (int i = 0; i < tok_count; ++i)
        {
            print_token(&tokens[i]);
        }
    }
    else
    {
        printf("!!! Error in: %s !!!\n", line);
    }
    
    printf("\n");
    free(tokens);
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
        process_line(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}
