# Clang 6 declaration checks

On x86-64 Ubuntu 24.04, run `tools/reconstruction/clang6.sh --setup` once.
This uses curl, sha256sum and dpkg-deb to download and extract pinned Ubuntu
18.04 packages under `target/clang6`. It leaves the system toolchain and
the persistent Ninja build unchanged. The compiler uses the host's libedit,
libstdc++, glibc and zlib. Use this historical compiler only on trusted inputs.
To reuse an existing installation, set `C6_CLANG6_ROOT` to the absolute path
of its `target/clang6/root` directory. Setup always writes to the local checkout.

After configuring the persistent Debug build, install the XP2 declaration
headers and run the incremental checks from the repository root.

```sh
python3 -B tools/reconstruction/eastl_flags.py
python3 -B tools/reconstruction/generate.py
python3 -B tools/reconstruction/check.py
python3 -B tools/reconstruction/layout.py
```

The wrapper selects Clang 6.0.0, C++17, `-O0 -g0` and libc++ 6000 (inline
namespace `std::__1`) with matching Bionic C headers. For focused native tests, the host C linker uses the static
libc++ and libc++abi archives from the isolated compiler installation. The setup script verifies the SHA-256 of the upstream archive
and unpacks it into `target/reconstruction`. For offline setup, place the
archive at `target/reconstruction/EASTL-3.05.02.tar.gz` before running it.

The check, standalone, layout and umbrella AST tools share the configured
EABase headers and select open-source EASTL 3.05.02 separately from the
simulator. This release has the [XP2 three-pointer vector and string
layouts](../../docs/templates/eastl/VectorBase.md) with an empty allocator,
32-bit container sizes and uncached lists. The XP2 hash map of two unsigned
integers occupies 40 bytes (DWARF DIE `0x80d60`). These checks establish
specific layout matches. The original EASTL revision remains unknown.

Run the installer again for a cache created before the vector correction.
After verifying and extracting the archive, it changes the iterator
`erase` overloads of `vector` and `vector_map` to take mutable iterators. The XP2 forward overloads at
`0x21dff10` and `0x27cba80` and the reverse overload at `0x2829a70` use
those parameter types. The reverse overloads call the forward ones.
The XP2 map wrapper at `0x27f7600` passes a mutable pair pointer.
This only affects the native reconstruction's copy of EASTL.

`EastlHashes.hpp` supplies declarations for the XP2 hash operators that
the public release lacks. Their bodies remain pending.
