#include "../inc/assembler.h"
#include "../inc/util.h"

/* DO NOT MODIFY THE GIVEN API*/
int assembler(FILE *input_file, FILE *output_file)
{
    char line[256]; // Assuming no line is longer than 255 characters
    while (fgets(line, sizeof(line), input_file))
    {
        // Process each line
        Token *tokens = malloc(sizeof(Token) * 10); // Simplification: assume no more than 10 tokens per line
        tokenize(line, tokens);
        ASTNode *ast = parse(tokens);
        uint32_t machine_code = encode_instruction(ast);
        dump_code(output_file, machine_code);

        // Cleanup
        free(tokens);
        free(ast);
    }
    return 0;
}
