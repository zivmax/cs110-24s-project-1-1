#include "../src/util.c" // Include your tokenizer implementation
#include <stdio.h>
#include <stdlib.h>

// Function to print a single token
void print_token(const Token *token)
{
    const char *type_strings[] = {
        "INS", "REG", "IMME", "ADDR", "UNKNOWN"};

    if (token->type < 0 || token->type > TOKEN_UNKNOWN)
    {
        printf("Invalid token type\t");
        return;
    }

    printf("|Type: %s, Text: %s\t|\t", type_strings[token->type], token->text);
}

// Function to tokenize and print all tokens for a single line
void process_line(char *line)
{
    Token *tokens = malloc(sizeof(Token) * 10); // Simplification: assume no more than 10 tokens per line
    size_t tok_count = tokenize(line, tokens);

    for (size_t i = 0; i < tok_count; ++i)
    {
        print_token(&tokens[i]);
    }
    printf("\n");
    free(tokens); // Assuming tokenize dynamically allocates the tokens array
}

int main()
{
    FILE *file = fopen("test.S", "r");
    if (!file)
    {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[256]; // Assuming no assembly line is longer than 255 characters
    while (fgets(line, sizeof(line), file))
    {
        process_line(line);
    }

    fclose(file);
    return EXIT_SUCCESS;
}
