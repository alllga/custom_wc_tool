#ifndef PARSER_H
#define PARSER_H

#include <stddef.h>

/**
 * @brief Error codes for the parser module.
 */
typedef enum {
    PARSER_OK = 0,
    PARSER_ERR_INVALID_ARG,
    PARSER_ERR_UNKNOWN_OPTION,
    PARSER_ERR_MISSING_FILE,
    PARSER_ERR_MEMORY,
    PARSER_ERR_INTERNAL
} parser_error_code_t;

/**
 * @brief Error structure for detailed error reporting.
 * Ordered from largest to smallest to minimize padding.
 */
typedef struct {
    const char *message;
    parser_error_code_t code;
} parser_error_t;

/**
 * @brief Supported command types.
 */
typedef enum {
    CMD_AAWC,
    CMD_BYTES,
    CMD_LINES,
    CMD_WORDS
} command_type_t;

/**
 * @brief Opaque pointer to the parser context.
 */
typedef struct parser_ctx parser_ctx_t;

/**
 * @brief Creates a new parser context.
 * 
 * @param ctx Pointer to the context pointer to be initialized.
 * @return parser_error_t Status of the operation.
 */
parser_error_t parser_create(parser_ctx_t **ctx);

/**
 * @brief Parses command line arguments.
 * 
 * @param ctx The parser context.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return parser_error_t Status of the operation.
 */
parser_error_t parser_parse(parser_ctx_t *ctx, int argc, char **argv);

/**
 * @brief Retrieves the command type from the context.
 * 
 * @param ctx The parser context.
 * @param cmd Pointer to store the command type.
 * @return parser_error_t Status of the operation.
 */
parser_error_t parser_get_command(const parser_ctx_t *ctx, command_type_t *cmd);

/**
 * @brief Retrieves the filename from the context.
 * 
 * @param ctx The parser context.
 * @param filename Pointer to store the filename string pointer.
 * @return parser_error_t Status of the operation.
 */
parser_error_t parser_get_filename(const parser_ctx_t *ctx, const char **filename);

/**
 * @brief Destroys the parser context and frees associated resources.
 * 
 * @param ctx The parser context to destroy.
 */
void parser_destroy(parser_ctx_t *ctx);

#endif /* PARSER_H */
