#pragma once

#include <cstdint>

namespace GameCore::Map::Improvement { struct Builder; }

namespace GameCore::Unit::Operations {
std::int32_t GetImprovementReference(const GameCore::Map::Improvement::Builder&, std::int32_t);
} // namespace GameCore::Unit::Operations
