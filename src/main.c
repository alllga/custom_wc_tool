#include "../include/counter.h"
#include "../include/parser.h"
#include <inttypes.h>
#include <stdio.h>

int main(int argc, char **argv) {
  parser_ctx_t *p_ctx = NULL;
  counter_res_t *c_res = NULL;
  parser_error_t p_err;
  counter_error_t c_err;

  /* Initialize parser */
  p_err = parser_create(&p_ctx);
  if (p_err.code != PARSER_OK) {
    fprintf(stderr, "Error: %s\n", p_err.message);
    return 1;
  }

  /* Parse arguments */
  p_err = parser_parse(p_ctx, argc, argv);
  if (p_err.code != PARSER_OK) {
    fprintf(stderr, "Error: %s\nUsage: custom_wc <-aawc|-c|-l|-w> <filename>\n",
            p_err.message);
    parser_destroy(p_ctx);
    return 1;
  }

  /* Initialize counter */
  c_err = counter_create(&c_res);
  if (c_err.code != COUNTER_OK) {
    fprintf(stderr, "Error: %s\n", c_err.message);
    parser_destroy(p_ctx);
    return 1;
  }

  const char *filename;
  parser_get_filename(p_ctx, &filename);

  /* Process file */
  c_err = counter_process_file(c_res, filename);
  if (c_err.code != COUNTER_OK) {
    fprintf(stderr, "Error: %s (%s)\n", c_err.message, filename);
    counter_destroy(c_res);
    parser_destroy(p_ctx);
    return 1;
  }

  command_type_t cmd;
  parser_get_command(p_ctx, &cmd);

  /* Print results based on command */
  printf("Filename: %s\n", filename);
  switch (cmd) {
  case CMD_AAWC:
    printf("Lines: %" PRIu64 "\nWords: %" PRIu64 "\nBytes: %" PRIu64 "\n",
           counter_get_lines(c_res), counter_get_words(c_res),
           counter_get_bytes(c_res));
    break;
  case CMD_BYTES:
    printf("Bytes: %" PRIu64 "\n", counter_get_bytes(c_res));
    break;
  case CMD_LINES:
    printf("Lines: %" PRIu64 "\n", counter_get_lines(c_res));
    break;
  case CMD_WORDS:
    printf("Words: %" PRIu64 "\n", counter_get_words(c_res));
    break;
  }

  counter_destroy(c_res);
  parser_destroy(p_ctx);
  return 0;
}
