#include "GameCore/Definition/starting_boosted_civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218540
void StartingBoostedCivic::SetCivic(const char* civic) {
    m_Civic = civic ? civic : "";
}

// Linux XP2 RVA 0x2218560
void StartingBoostedCivic::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x226f0e0
StartingBoostedCivic::StartingBoostedCivic() = default;

// Linux XP2 RVA 0x2280630
// Linux XP2 RVA 0x2280660
StartingBoostedCivic::~StartingBoostedCivic() = default;

// Linux XP2 RVA 0x231e620
void StartingBoostedCivic::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
