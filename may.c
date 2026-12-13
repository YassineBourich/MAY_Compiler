#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser/ast.h"
#include "semantic_analyzer/semantic.h"
#include "ir/ir.h"
#include "machine_code/risc_v/riscv.h"

extern FILE *yyin;
extern int yyparse(void);
extern int yylex_destroy(void);
extern int frontend_error_count;
extern AstNode *root;

static void print_usage(const char *prog) {
    fprintf(stderr, "Usage: %s [options] [input.may]\n", prog);
    fprintf(stderr, "Options:\n");
    fprintf(stderr, "  --ast        Print the AST\n");
    fprintf(stderr, "  --ir         Print the quadruple IR\n");
    fprintf(stderr, "  -o <file>    Write RISC-V assembly to <file> (default: stdout)\n");
}

int main(int argc, char **argv) {
    const char *input_path = NULL;
    const char *output_path = NULL;
    int dump_ast = 0;
    int dump_ir = 0;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--ast") == 0) {
            dump_ast = 1;
        } else if (strcmp(argv[i], "--ir") == 0) {
            dump_ir = 1;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: -o requires an output file path\n");
                return 1;
            }
            output_path = argv[++i];
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (argv[i][0] == '-') {
            fprintf(stderr, "Error: unknown option '%s'\n", argv[i]);
            print_usage(argv[0]);
            return 1;
        } else {
            input_path = argv[i];
        }
    }

    if (input_path) {
        yyin = fopen(input_path, "r");
        if (!yyin) {
            perror(input_path);
            return 1;
        }
    }

    SemanticContext sem;
    semantic_context_init(&sem);
    IRProgram ir = {0};
    int status = 0;

    int parse_status = yyparse();
    if (root == NULL) {
        status = (parse_status == 2) ? 2 : 1;
    } else {
        if (dump_ast) {
            puts("=== AST ===");
            ast_print(root, 0);
        }

        int sem_status = semantic_check_program(&sem, root);
        if (parse_status != 0 || frontend_error_count != 0 || sem_status != 0) {
            status = (parse_status == 2) ? 2 : 1;
        } else if (ir_generate(root, &ir) != 0) {
            status = 1;
        } else {
            if (dump_ir) {
                ir_dump(&ir);
            }
            FILE *out = stdout;
            if (output_path) {
                out = fopen(output_path, "w");
                if (!out) {
                    perror(output_path);
                    status = 1;
                }
            }
            if (status == 0) {
                if (riscv_generate(&ir, &sem, out) != 0) {
                    status = 1;
                }
                if (output_path && out) fclose(out);
            }
        }
    }

    if (input_path && yyin) fclose(yyin);
    ir_free(&ir);
    ast_free_all();
    semantic_context_destroy(&sem);
    yylex_destroy();
    return status;
}
