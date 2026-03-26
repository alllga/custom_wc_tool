#include "../include/counter.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 8192

/**
 * @brief Implementation of the counter results context.
 * Members are ordered from largest to smallest.
 */
struct counter_res {
  uint64_t bytes;
  uint64_t lines;
  uint64_t words;
};

counter_error_t counter_create(counter_res_t **res) {
  if (res == NULL) {
    return (counter_error_t){.message = "Invalid result pointer",
                             .code = COUNTER_ERR_INVALID_ARG};
  }

  *res = malloc(sizeof(struct counter_res));
  if (*res == NULL) {
    return (counter_error_t){.message = "Memory allocation failed",
                             .code = COUNTER_ERR_MEMORY};
  }

  (*res)->bytes = 0;
  (*res)->lines = 0;
  (*res)->words = 0;

  return (counter_error_t){.message = "OK", .code = COUNTER_OK};
}

counter_error_t counter_process_file(counter_res_t *res, const char *filename) {
  if (res == NULL || filename == NULL) {
    return (counter_error_t){.message = "Invalid arguments",
                             .code = COUNTER_ERR_INVALID_ARG};
  }

  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    return (counter_error_t){.message = "Failed to open file",
                             .code = COUNTER_ERR_FILE_OPEN};
  }

  uint8_t buffer[BUFFER_SIZE];
  size_t bytes_read;
  int in_word = 0;

  res->bytes = 0;
  res->lines = 0;
  res->words = 0;

  while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, file)) > 0) {
    res->bytes += (uint64_t)bytes_read;
    for (size_t i = 0; i < bytes_read; ++i) {
      uint8_t c = buffer[i];

      if (c == '\n') {
        res->lines++;
      }

      if (isspace(c)) {
        in_word = 0;
      } else if (!in_word) {
        in_word = 1;
        res->words++;
      }
    }
  }

  if (ferror(file)) {
    fclose(file);
    return (counter_error_t){.message = "Error reading file",
                             .code = COUNTER_ERR_FILE_READ};
  }

  fclose(file);
  return (counter_error_t){.message = "OK", .code = COUNTER_OK};
}

uint64_t counter_get_bytes(const counter_res_t *res) {
  return (res != NULL) ? res->bytes : 0;
}

uint64_t counter_get_lines(const counter_res_t *res) {
  return (res != NULL) ? res->lines : 0;
}

uint64_t counter_get_words(const counter_res_t *res) {
  return (res != NULL) ? res->words : 0;
}

void counter_destroy(counter_res_t *res) {
  if (res != NULL) {
    free(res);
  }
}
