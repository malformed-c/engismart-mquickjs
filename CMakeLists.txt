# ESP-IDF component for mquickjs (Bellard's MicroQuickJS).
# Engine + tiny math/util deps, the example stdlib + C-function table, and an
# on-device eval smoke test. Generated headers (mquickjs_atom.h,
# example_stdlib.h) are pre-built for a 32-bit target (-m32). Phase 3 will move
# the codegen into CMake and replace the example stdlib with Clay/UI bindings.
idf_component_register(SRCS "mquickjs.c" "dtoa.c" "libm.c" "cutils.c"
                            "example.c" "mq_smoke.c"
                       INCLUDE_DIRS ".")

# Vendored third-party engine: -fno-analyzer speeds up the huge mquickjs.c and
# avoids analyzer false positives. Warnings (-Wall -Wextra) still print but are
# non-fatal now that -Werror is stripped project-wide.
target_compile_options(${COMPONENT_LIB} PRIVATE -fno-analyzer)
