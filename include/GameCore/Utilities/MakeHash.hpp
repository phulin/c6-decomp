#pragma once

#include <cstdint>

namespace GameCore::Utilities {

[[nodiscard]] std::uint32_t MakeHash(const char* name);

} // namespace GameCore::Utilities
