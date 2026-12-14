#include "GameCore/Definition/civilization_citizen_name.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21efc90
void CivilizationCitizenName::SetCitizenName(const char* citizenName) {
    m_CitizenName = citizenName ? citizenName : "";
}

// Linux XP2 RVA 0x21efcb0
void CivilizationCitizenName::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x222a420
CivilizationCitizenName::CivilizationCitizenName() = default;

// Linux XP2 RVA 0x2279fb0
// Linux XP2 RVA 0x2279fe0
CivilizationCitizenName::~CivilizationCitizenName() = default;

// Linux XP2 RVA 0x231b390
void CivilizationCitizenName::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
