#include "GameCore/Definition/named_river_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22041c0
void NamedRiverCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x22041e0
void NamedRiverCivilization::SetNamedRiverType(const char* namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
}

// Linux XP2 RVA 0x2240800
NamedRiverCivilization::NamedRiverCivilization() = default;

// Linux XP2 RVA 0x227e540
// Linux XP2 RVA 0x227e570
NamedRiverCivilization::~NamedRiverCivilization() = default;

// Linux XP2 RVA 0x231d270
void NamedRiverCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
