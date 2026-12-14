#include "GameCore/Unit/Operations/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d97f20
std::int32_t GetImprovementReference(const GameCore::Map::Improvement::Builder& world, std::int32_t key) {
    return world.GetImprovementReference(key);
}

} // namespace GameCore::Unit::Operations
