#include "phxjs_eval.h"
#include "duktape.h"
#include <stdlib.h>
#include <string.h>

#define PHXJS_HEAP_BYTES (16U * 1024U * 1024U)
#define PHXJS_INTERRUPT_CHECKS 64U

/* The union preserves pointer and double alignment for Duktape allocations.
 * The quota covers Duktape's requested bytes plus our per-allocation header.
 */
typedef union allocation_header {
 size_t charged;
 double alignment;
 void *pointer_alignment;
} allocation_header;
struct eval_state {
 size_t charged;
 unsigned checks;
 int memory_denied;
 int timed_out;
 const char *source;
 size_t length;
};

static int amount(struct eval_state *s, size_t bytes, size_t old, size_t *total) {
 if (bytes > PHXJS_HEAP_BYTES - sizeof(allocation_header)) {
  s->memory_denied = 1; return 0;
 }
 *total = bytes + sizeof(allocation_header);
 if (old > s->charged || *total > PHXJS_HEAP_BYTES - (s->charged - old)) {
  s->memory_denied = 1; return 0;
 }
 return 1;
}
static void *limited_alloc(void *udata, duk_size_t size) {
 struct eval_state *s = udata;
 allocation_header *p;
 size_t total;
 if (!size) return NULL;
 if (!amount(s, size, 0, &total)) return NULL;
 p = malloc(total);
 if (!p) { s->memory_denied = 1; return NULL; }
 p->charged = total;
 s->charged += total;
 return p + 1;
}
static void limited_free(void *udata, void *ptr) {
 struct eval_state *s = udata;
 allocation_header *p;
 if (!ptr) return;
 p = (allocation_header *)ptr - 1;
 s->charged -= p->charged;
 free(p);
}
static void *limited_realloc(void *udata, void *ptr, duk_size_t size) {
 struct eval_state *s = udata;
 allocation_header *p, *q;
 size_t old, total;
 if (!ptr) return limited_alloc(udata, size);
 if (!size) { limited_free(udata, ptr); return NULL; }
 p = (allocation_header *)ptr - 1;
 old = p->charged;
 if (!amount(s, size, old, &total)) return NULL;
 q = realloc(p, total);
 if (!q) { s->memory_denied = 1; return NULL; }
 q->charged = total;
 s->charged = s->charged - old + total;
 return q + 1;
}
int phoenix_js_timeout_check(void *udata) {
 struct eval_state *s = udata;
 if (s->checks == 0) { s->timed_out = 1; return 1; }
 --s->checks;
 return 0;
}
static duk_ret_t evaluate(duk_context *ctx, void *udata) {
 struct eval_state *s = udata;
 /* Source push itself can allocate; keep it inside the protected call. */
 duk_push_lstring(ctx, s->source, s->length);
 duk_eval(ctx);
 if (duk_is_undefined(ctx, -1)) duk_push_null(ctx);
 duk_json_encode(ctx, -1);
 return 1;
}
enum phxjs_result phxjs_eval(const char *source, size_t length, char *out, size_t capacity) {
 struct eval_state s = {0, PHXJS_INTERRUPT_CHECKS, 0, 0, source, length};
 duk_context *ctx;
 const char *value;
 duk_size_t n;
 enum phxjs_result result = PHXJS_SCRIPT_ERROR;
 if (!source || !out || !capacity || !length || length > 65536U)
  return PHXJS_BAD_ARGUMENT;
 out[0] = 0;
 ctx = duk_create_heap(limited_alloc, limited_realloc, limited_free, &s, NULL);
 if (!ctx) return PHXJS_MEMORY_LIMIT;
 if (duk_safe_call(ctx, evaluate, &s, 0, 1) == DUK_EXEC_SUCCESS) {
  value = duk_get_lstring(ctx, -1, &n);
  if (value && n < capacity) {
   memcpy(out, value, n); out[n] = 0; result = PHXJS_SUCCESS;
  } else result = PHXJS_OUTPUT_TOO_SHORT;
 } else if (s.timed_out) result = PHXJS_EXEC_LIMIT;
 else if (s.memory_denied) result = PHXJS_MEMORY_LIMIT;
 duk_destroy_heap(ctx);
 return result;
}
