#include "../include/parser.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief Implementation of the parser context.
 * Members are ordered from largest to smallest to minimize padding.
 */
struct parser_ctx {
  const char *filename;
  command_type_t command;
};

parser_error_t parser_create(parser_ctx_t **ctx) {
  if (ctx == NULL) {
    return (parser_error_t){.message = "Invalid context pointer",
                            .code = PARSER_ERR_INVALID_ARG};
  }

  *ctx = malloc(sizeof(struct parser_ctx));
  if (*ctx == NULL) {
    return (parser_error_t){.message = "Memory allocation failed",
                            .code = PARSER_ERR_MEMORY};
  }

  (*ctx)->filename = NULL;
  (*ctx)->command = CMD_AAWC;

  return (parser_error_t){.message = "OK", .code = PARSER_OK};
}

parser_error_t parser_parse(parser_ctx_t *ctx, int argc, char **argv) {
  if (ctx == NULL || argv == NULL || argc < 3) {
    return (parser_error_t){.message = "Insufficient arguments",
                            .code = PARSER_ERR_MISSING_FILE};
  }

  const char *option = argv[1];
  const char *filename = argv[2];

  /* Validation for empty filename as required by tests */
  if (filename[0] == '\0') {
    return (parser_error_t){.message = "Filename cannot be empty",
                            .code = PARSER_ERR_INVALID_ARG};
  }

  if (strcmp(option, "-aawc") == 0) {
    ctx->command = CMD_AAWC;
  } else if (strcmp(option, "-c") == 0) {
    ctx->command = CMD_BYTES;
  } else if (strcmp(option, "-l") == 0) {
    ctx->command = CMD_LINES;
  } else if (strcmp(option, "-w") == 0) {
    ctx->command = CMD_WORDS;
  } else {
    return (parser_error_t){.message = "Unknown option",
                            .code = PARSER_ERR_UNKNOWN_OPTION};
  }

  ctx->filename = filename;

  return (parser_error_t){.message = "OK", .code = PARSER_OK};
}

parser_error_t parser_get_command(const parser_ctx_t *ctx,
                                  command_type_t *cmd) {
  if (ctx == NULL || cmd == NULL) {
    return (parser_error_t){.message = "Invalid arguments",
                            .code = PARSER_ERR_INVALID_ARG};
  }
  *cmd = ctx->command;
  return (parser_error_t){.message = "OK", .code = PARSER_OK};
}

parser_error_t parser_get_filename(const parser_ctx_t *ctx,
                                   const char **filename) {
  if (ctx == NULL || filename == NULL) {
    return (parser_error_t){.message = "Invalid arguments",
                            .code = PARSER_ERR_INVALID_ARG};
  }
  *filename = ctx->filename;
  return (parser_error_t){.message = "OK", .code = PARSER_OK};
}

void parser_destroy(parser_ctx_t *ctx) {
  if (ctx != NULL) {
    free(ctx);
  }
}
