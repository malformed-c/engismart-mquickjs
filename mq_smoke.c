/* On-device smoke test for MicroQuickJS: instantiate a context with the
 * (example) stdlib, evaluate a small script, and print the result over serial.
 * js_stdlib + its C functions live in example.c; we just extern the symbol. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "mquickjs.h"

extern const JSSTDLibraryDef js_stdlib;

static void mq_log(void *opaque, const void *buf, size_t len) {
  fwrite(buf, 1, len, stdout);
}

void mq_smoke(void) {
  size_t mem_size = 65536;
  uint8_t *mem = (uint8_t *)malloc(mem_size);
  if (!mem) {
    printf("mqjs smoke: OOM allocating %u bytes\n", (unsigned)mem_size);
    return;
  }
  JSContext *ctx = JS_NewContext(mem, mem_size, &js_stdlib);
  JS_SetLogFunc(ctx, mq_log);

  const char *src = "var s = 0; for (var i = 1; i <= 10; i++) s += i; s";
  // JS_EVAL_RETVAL: return the last expression's value (else eval -> undefined)
  JSValue val = JS_Eval(ctx, src, strlen(src), "smoke", JS_EVAL_RETVAL);
  if (JS_IsException(val)) {
    printf("mqjs smoke: EXCEPTION evaluating script\n");
  } else {
    int r = 0;  // JS_ToInt32 out-param is int* (int32_t is long on xtensa)
    JS_ToInt32(ctx, &r, val);
    printf("mqjs smoke: sum(1..10) = %d  (expect 55)\n", r);
  }

  JS_FreeContext(ctx);
  free(mem);
}
