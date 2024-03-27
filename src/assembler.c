#include "../inc/assembler.h"
#include "../inc/util.h"

/* DO NOT MODIFY THE GIVEN API*/
int assembler(FILE *input_file, FILE *output_file)
{
    char line[256]; // Assuming no line is longer than 255 characters
    while (fgets(line, sizeof(line), input_file))
    {
        // Process each line
        Token *tokens = (Token *) malloc(sizeof(Token) * 4);
        ASTTree ast = (ASTTree) malloc(sizeof(ASTNode) * 4);

        if (tokenize(line, tokens) != -1 && parse(tokens, ast) != -1)
        {
            machineCodes machine_codes = encode_AST(ast);
            dump_code(output_file, machine_codes);
        }
        else
        {
            dump_error_information(output_file);
        }

        // Cleanup
        free(tokens);
        free(ast);
    }
    return 0;
}
