#include "GameCore/Definition/starting_building.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218740
void StartingBuilding::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x2218760
void StartingBuilding::SetDistrict(const char* district) {
    if (district) m_District = district;
    else m_District.reset();
}

// Linux XP2 RVA 0x22187c0
void StartingBuilding::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x22187e0
void StartingBuilding::SetMinDifficulty(const char* minDifficulty) {
    if (minDifficulty) m_MinDifficulty = minDifficulty;
    else m_MinDifficulty.reset();
}

// Linux XP2 RVA 0x226f5c0
StartingBuilding::StartingBuilding() = default;

// Linux XP2 RVA 0x22806d0
// Linux XP2 RVA 0x2280710
StartingBuilding::~StartingBuilding() = default;

// Linux XP2 RVA 0x231e680
void StartingBuilding::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
