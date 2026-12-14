#pragma once

#include <cstdint>

namespace c6::builder { struct World; }

namespace GameCore::Unit::Operations {
std::int32_t GetImprovementReference(const c6::builder::World&, std::int32_t);
} // namespace GameCore::Unit::Operations
