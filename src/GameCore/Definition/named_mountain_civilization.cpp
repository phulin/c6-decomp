#include "GameCore/Definition/named_mountain_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203d20
void NamedMountainCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203d40
void NamedMountainCivilization::SetNamedMountainType(const char* namedMountainType) {
    m_NamedMountainType = namedMountainType ? namedMountainType : "";
}

// Linux XP2 RVA 0x22401c0
NamedMountainCivilization::NamedMountainCivilization() = default;

// Linux XP2 RVA 0x227e3e0
// Linux XP2 RVA 0x227e410
NamedMountainCivilization::~NamedMountainCivilization() = default;

// Linux XP2 RVA 0x231d1d0
void NamedMountainCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
