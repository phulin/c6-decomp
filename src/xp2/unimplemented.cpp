#include "xp2/types.hpp"

#include <cstdio>
#include <cstdlib>

namespace xp2 {

[[noreturn]] void unimplemented(std::uintptr_t rva) noexcept {
    std::fprintf(stderr, "Unimplemented XP2 method at 0x%zx\n", static_cast<std::size_t>(rva));
    std::abort();
}

} // namespace xp2
