#include "GameCore/Definition/named_sea_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204410
void NamedSeaCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2204430
void NamedSeaCivilization::SetNamedSeaType(const char* namedSeaType) {
    m_NamedSeaType = namedSeaType ? namedSeaType : "";
}

// Linux XP2 RVA 0x2240b20
NamedSeaCivilization::NamedSeaCivilization() = default;

// Linux XP2 RVA 0x227e5f0
// Linux XP2 RVA 0x227e620
NamedSeaCivilization::~NamedSeaCivilization() = default;

// Linux XP2 RVA 0x231d2c0
void NamedSeaCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
