#include <cmocka.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Helper to execute the command and capture output.
 */
static void check_command_output(const char *cmd,
                                 const char *expected_pattern) {
  char buffer[1024];
  FILE *fp = popen(cmd, "r");
  if (fp == NULL) {
    fail_msg("Failed to run command: %s", cmd);
  }

  char result[2048] = {0};
  while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    if (strlen(result) + strlen(buffer) < sizeof(result)) {
      strcat(result, buffer);
    }
  }
  pclose(fp);

  if (strstr(result, expected_pattern) == NULL) {
    fail_msg("Expected pattern '%s' not found in output: %s", expected_pattern,
             result);
  }
}

/**
 * @brief Test for integration with -c option.
 */
static void test_integration_bytes(void **state) {
  (void)state;
  system("echo -n 'hello' > test_int.txt");
  check_command_output("./custom_wc -c test_int.txt", "Bytes: 5");
  remove("test_int.txt");
}

/**
 * @brief Test for integration with -aawc option.
 */
static void test_integration_aawc(void **state) {
  (void)state;
  system("echo 'line1\nline2' > test_int_aawc.txt");
  check_command_output("./custom_wc -aawc test_int_aawc.txt", "Lines: 2");
  check_command_output("./custom_wc -aawc test_int_aawc.txt", "Words: 2");
  check_command_output("./custom_wc -aawc test_int_aawc.txt", "Bytes: 12");
  remove("test_int_aawc.txt");
}

int main(void) {
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(test_integration_bytes),
      cmocka_unit_test(test_integration_aawc),
  };

  return cmocka_run_group_tests(tests, NULL, NULL);
}
