#ifndef COUNTER_H
#define COUNTER_H

#include <stddef.h>
#include <stdint.h>

/**
 * @brief Error codes for the counter module.
 */
typedef enum {
    COUNTER_OK = 0,
    COUNTER_ERR_FILE_OPEN,
    COUNTER_ERR_FILE_READ,
    COUNTER_ERR_INVALID_ARG,
    COUNTER_ERR_MEMORY
} counter_error_code_t;

/**
 * @brief Error structure for the counter module.
 */
typedef struct {
    const char *message;
    counter_error_code_t code;
} counter_error_t;

/**
 * @brief Opaque pointer to the counter results.
 */
typedef struct counter_res counter_res_t;

/**
 * @brief Creates a counter results object.
 * 
 * @param res Pointer to the result pointer.
 * @return counter_error_t Status.
 */
counter_error_t counter_create(counter_res_t **res);

/**
 * @brief Processes a file and counts bytes, lines, and words.
 * 
 * @param res The result object to update.
 * @param filename The file to process.
 * @return counter_error_t Status.
 */
counter_error_t counter_process_file(counter_res_t *res, const char *filename);

/**
 * @brief Gets the byte count.
 */
uint64_t counter_get_bytes(const counter_res_t *res);

/**
 * @brief Gets the line count.
 */
uint64_t counter_get_lines(const counter_res_t *res);

/**
 * @brief Gets the word count.
 */
uint64_t counter_get_words(const counter_res_t *res);

/**
 * @brief Destroys the counter result object.
 */
void counter_destroy(counter_res_t *res);

#endif /* COUNTER_H */
