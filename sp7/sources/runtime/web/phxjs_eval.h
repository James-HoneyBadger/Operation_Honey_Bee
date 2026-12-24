#ifndef PHXJS_EVAL_H
#define PHXJS_EVAL_H
#include <stddef.h>
enum phxjs_result {
 PHXJS_SUCCESS, PHXJS_BAD_ARGUMENT, PHXJS_SCRIPT_ERROR,
 PHXJS_OUTPUT_TOO_SHORT, PHXJS_MEMORY_LIMIT, PHXJS_EXEC_LIMIT
};
enum phxjs_result phxjs_eval(const char *source, size_t length, char *out, size_t capacity);
int phoenix_js_timeout_check(void *udata);
#endif
