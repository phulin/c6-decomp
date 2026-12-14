#include "GameCore/Definition/starting_government.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218aa0
void StartingGovernment::SetEra(const char* era) {
    m_Era = era ? era : "";
}

// Linux XP2 RVA 0x2218ac0
void StartingGovernment::SetGovernment(const char* government) {
    m_Government = government ? government : "";
}

// Linux XP2 RVA 0x226fce0
StartingGovernment::StartingGovernment() = default;

// Linux XP2 RVA 0x2280780
// Linux XP2 RVA 0x22807b0
StartingGovernment::~StartingGovernment() = default;

// Linux XP2 RVA 0x231e6e0
void StartingGovernment::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
