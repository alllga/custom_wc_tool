#include "../include/counter.h"
#include <cmocka.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/**
 * @brief Helper to create a dummy file for testing.
 */
static void create_test_file(const char *filename, const char *content) {
  FILE *f = fopen(filename, "w");
  assert_non_null(f);
  fputs(content, f);
  fclose(f);
}

/**
 * @brief Test for byte, line, and word counting on a simple file.
 */
static void test_counter_process_simple(void **state) {
  (void)state;
  const char *test_file = "test_simple.txt";
  create_test_file(test_file, "hello world\nthis is a test\n");

  counter_res_t *res = NULL;
  counter_create(&res);

  counter_error_t err = counter_process_file(res, test_file);
  assert_int_equal(err.code, COUNTER_OK);

  /*
   * "hello world\n" -> 12 bytes, 1 line, 2 words
   * "this is a test\n" -> 15 bytes, 1 line, 4 words
   * Total: 27 bytes, 2 lines, 6 words
   */
  assert_int_equal(counter_get_bytes(res), 27);
  assert_int_equal(counter_get_lines(res), 2);
  assert_int_equal(counter_get_words(res), 6);

  counter_destroy(res);
  remove(test_file);
}

/**
 * @brief Test for file open error.
 */
static void test_counter_process_nonexistent(void **state) {
  (void)state;
  counter_res_t *res = NULL;
  counter_create(&res);

  counter_error_t err = counter_process_file(res, "nonexistent.txt");
  assert_int_equal(err.code, COUNTER_ERR_FILE_OPEN);

  counter_destroy(res);
}

int main(void) {
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(test_counter_process_simple),
      cmocka_unit_test(test_counter_process_nonexistent),
  };

  return cmocka_run_group_tests(tests, NULL, NULL);
}
