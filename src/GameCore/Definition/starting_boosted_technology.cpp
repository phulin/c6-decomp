#include "GameCore/Definition/starting_boosted_technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218640
void StartingBoostedTechnology::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2218660
void StartingBoostedTechnology::SetTechnology(const char* technology) {
    m_Technology = technology ? technology : "";
}

// Linux XP2 RVA 0x226f350
StartingBoostedTechnology::StartingBoostedTechnology() = default;

// Linux XP2 RVA 0x2280680
// Linux XP2 RVA 0x22806b0
StartingBoostedTechnology::~StartingBoostedTechnology() = default;

// Linux XP2 RVA 0x231e650
void StartingBoostedTechnology::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
