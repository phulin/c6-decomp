#include "GameCore/Definition/starting_civic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189a0
void StartingCivic::SetCivic(const char* civic) {
    m_Civic = civic ? civic : "";
}

// Linux XP2 RVA 0x22189c0
void StartingCivic::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x226fa70
StartingCivic::StartingCivic() = default;

// Linux XP2 RVA 0x2280730
// Linux XP2 RVA 0x2280760
StartingCivic::~StartingCivic() = default;

// Linux XP2 RVA 0x231e6b0
void StartingCivic::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
