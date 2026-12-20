#!/usr/bin/env bash
# Isolated x86-64 Linux compiler for declaration checks. Test links use host cc with the static libc++ archives.
# SHA-256 values from the signed Ubuntu Bionic release indices (main and
# universe, binary-amd64/Packages.xz), verified via ubuntu-archive-keyring.
set -euo pipefail
cache=$(cd "$(dirname "$0")/../.." && pwd)/target/clang6
root=$cache/root

if [[ ${1:-} == --setup ]]; then
    mkdir -p "$cache"
    cd "$cache"
    while read -r hash path; do
        package=${path##*/}
        if [[ ! -f $package ]]; then
            curl --fail --show-error --location --retry 3 \
                "https://archive.ubuntu.com/ubuntu/$path" -o "$package.part"
            mv "$package.part" "$package"
        fi
        echo "$hash  $package" | sha256sum --check -
        dpkg-deb --extract "$package" "$root"
    done <<'PACKAGES'
e426c70a940a7d0c5c95823a5fd01f26bd8bcb08d109df2f8c96c439da8dc440 pool/main/g/glibc/libc6-dev_2.27-3ubuntu1_amd64.deb
fa26945b0aadfc72ec623c68be9cc59235a7fe42e2388f7015fd131f4fb06dc9 pool/main/libf/libffi/libffi6_3.2.1-8_amd64.deb
c0467781913f8a59e60b63efcbf334f17058128076c1b265803d98e9e93815cd pool/main/libj/libjsoncpp/libjsoncpp1_1.7.4-3_amd64.deb
62608aa70d922c8502d72d3f11a5c9d66f4bb680695cf9c7d6ff9acf9632a8a5 pool/main/l/llvm-toolchain-6.0/libllvm6.0_6.0-1ubuntu2_amd64.deb
450bf945387029bee91d8eea76deacb8df907a1f6641fbce388933d1fdfb5a0d pool/main/n/ncurses/libtinfo5_6.1-1ubuntu1_amd64.deb
4a73fc5ea2d0284e9c9c84cba68cbe5880505afbae0a3201c65c336daf8f8239 pool/main/l/linux/linux-libc-dev_4.15.0-20.21_amd64.deb
a8ca3b38fd3b5ae54793ddcefa7c5023970ba0ae6d9dcfaef8c2cabaa7ae5914 pool/universe/l/llvm-toolchain-6.0/clang-6.0_6.0-1ubuntu2_amd64.deb
f19bf65d3c3ad0d4756eb0ee128f642bc06360aa083413b734ad769bcceb3066 pool/universe/libc/libc++/libc++-dev_6.0-2_amd64.deb
1399a223f483712f7145adb4f69a7721f38bf0d985abf0ebff03bc32b0ae0fba pool/universe/libc/libc++/libc++abi-dev_6.0-2_amd64.deb
bcf3358a1619735ca3b1a344c8f2267381c113c73b41fe440444972d4e2f516d pool/universe/l/llvm-toolchain-6.0/libclang-common-6.0-dev_6.0-1ubuntu2_amd64.deb
PACKAGES
    set -- --version
else
    root=${C6_CLANG6_ROOT:-$root}
fi
if [[ ! -x $root/usr/bin/clang++-6.0 ]]; then
    echo "Run $0 --setup to extract the Clang 6 packages." >&2
    exit 1
fi

export LD_LIBRARY_PATH="$root/usr/lib/x86_64-linux-gnu:$root/lib/x86_64-linux-gnu"
exec "$root/usr/bin/clang++-6.0" --sysroot="$root" -stdlib=libc++ -std=c++17 -O0 -g0 "$@"
