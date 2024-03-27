#include "../inc/assembler.h"
#include "../inc/util.h"

/* DO NOT MODIFY THE GIVEN API*/
int assembler(FILE *input_file, FILE *output_file)
{
    char line[256]; // Assuming no line is longer than 255 characters
    while (fgets(line, sizeof(line), input_file))
    {
        // Process each line
        Token *tokens = (Token *) calloc(4, sizeof(Token));
        ASTNode *ast_root = (ASTNode *) calloc(1, sizeof(ASTNode));

        if (tokenize(line, tokens) != -1 && parse(tokens, ast_root) != -1)
        {
            machineCodes machine_codes = encode_AST(ast_root);
            dump_code(output_file, machine_codes);
        }
        else
        {
            dump_error_information(output_file);
        }

        // Cleanup
        free(tokens);
        freeAST(ast_root);
    }
    return 0;
}
