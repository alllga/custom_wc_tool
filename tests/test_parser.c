#include "../include/parser.h"
#include <cmocka.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

/**
 * @brief Test for successful parser context creation.
 */
static void test_parser_create_success(void **state) {
  (void)state;
  parser_ctx_t *ctx = NULL;
  parser_error_t err = parser_create(&ctx);

  assert_int_equal(err.code, PARSER_OK);
  assert_non_null(ctx);

  parser_destroy(ctx);
}

/**
 * @brief Test that parsing fails when an empty string is provided as a
 * filename.
 */
static void test_parser_parse_empty_filename(void **state) {
  (void)state;
  parser_ctx_t *ctx = NULL;
  parser_create(&ctx);

  char *argv[] = {"custom_wc", "-c", ""};
  int argc = 3;

  parser_error_t err = parser_parse(ctx, argc, argv);

  /* Ensure the parser returns an error code for empty filename */
  assert_int_equal(err.code, PARSER_ERR_INVALID_ARG);

  parser_destroy(ctx);
}

int main(void) {
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(test_parser_create_success),
      cmocka_unit_test(test_parser_parse_empty_filename),
  };

  return cmocka_run_group_tests(tests, NULL, NULL);
}
