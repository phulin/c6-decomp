# Clang 6 declaration checks

On x86-64 Ubuntu 24.04, run `tools/reconstruction/clang6.sh --setup` once.
This uses curl, sha256sum and dpkg-deb to download and extract pinned Ubuntu
18.04 packages under `target/clang6`. It leaves the system toolchain and
the persistent Ninja build unchanged. The compiler uses the host's libedit,
libstdc++, glibc and zlib. Use this historical compiler only on trusted inputs.
To reuse an existing installation, set `C6_CLANG6_ROOT` to the absolute path
of its `target/clang6/root` directory. Setup always writes to the local checkout.

For declaration checks in Ninja, invoke `tools/reconstruction/clang6.sh`
with `-fsyntax-only` and the generated input. The wrapper selects Clang 6.0.0,
C++17, `-O0 -g0` and libc++ 6000 (inline namespace `std::__1`) with matching
Bionic C headers. It supplies no link environment. Pass
`@target/cpp/eastl-probe-flags.txt` from the checkout root for CMake's
EASTL and EABase includes and definitions. With paths containing spaces,
read the file line by line and pass each line as a separate argument.

To inspect header selection after configuring the existing Debug build,
preprocess a representative include set from the checkout root.

```sh
printf '#include <vector>\n#include <EASTL/vector.h>\n' |
  tools/reconstruction/clang6.sh @target/cpp/eastl-probe-flags.txt -E -v -x c++ - >/dev/null
```

Preprocessing checks include resolution only. The generated declarations
still need a syntax check. The libc++ ABI namespace alone cannot establish
the XP2 library revision or the layout of any particular specialization.
