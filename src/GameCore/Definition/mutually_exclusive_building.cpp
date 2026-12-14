#include "GameCore/Definition/mutually_exclusive_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203500
void MutuallyExclusiveBuilding::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x2203520
void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuilding(const char* mutuallyExclusiveBuilding) {
    m_MutuallyExclusiveBuilding = mutuallyExclusiveBuilding ? mutuallyExclusiveBuilding : "";
}

// Linux XP2 RVA 0x223f4f0
MutuallyExclusiveBuilding::MutuallyExclusiveBuilding() = default;

// Linux XP2 RVA 0x227e180
// Linux XP2 RVA 0x227e1b0
MutuallyExclusiveBuilding::~MutuallyExclusiveBuilding() = default;

// Linux XP2 RVA 0x231d0d0
void MutuallyExclusiveBuilding::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
