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

        if (tokenize(line, tokens) && parse(tokens, ast_root))
        {
            machineCode *machine_codes = NULL;
            size_t code_num = encode(ast_root, &machine_codes);
            if (code_num == 0) { dump_error_information(output_file); }
            for (size_t i = 0; i < code_num; i++)
            {
                dump_code(output_file, machine_codes[i]);
            }
            free(machine_codes);
        }
        else
        {
            dump_error_information(output_file);
        }

        // Cleanup
        free(tokens);
        free_AST(&ast_root);
    }
    return 0;
}
