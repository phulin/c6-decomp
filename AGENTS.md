# Tool usage

- Set poll and wait timeouts to at least 300 seconds. Return early on completion or relevant updates.
- Set `max_output_tokens` or `max_tokens` to 10,000 when supported.
- Batch independent reads and searches when practical.

# C++

Use C++17 features supported by Clang 6 and libc++ 6 for all new code,
generated headers and tests. Native code lives in `native/src` and tests
in `native/tests`. See the [native setup](tools/reconstruction/README.md).

# Builds and tests

Reuse each checkout's incremental Debug build in `target/cpp` without cleaning.
Configure only on first use or when settings change.

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
~~~

Build affected targets and run focused tests in the same checkout. Report
results and reuse passing checks unless integration changes warrant a rerun.
Keep optimized code generation separate from tests.

For a native test, substitute its path in
`python3 -B tools/reconstruction/check.py --test native/tests/Example.cpp`.

If sources or headers change during a build, check for stale objects with
`python3 -B tools/rebuild_cost.py` (add `--native` for native builds).
Rebuild affected targets and rerun their tests.
