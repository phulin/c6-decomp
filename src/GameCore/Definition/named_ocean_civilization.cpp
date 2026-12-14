#include "GameCore/Definition/named_ocean_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203f70
void NamedOceanCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203f90
void NamedOceanCivilization::SetNamedOceanType(const char* namedOceanType) {
    m_NamedOceanType = namedOceanType ? namedOceanType : "";
}

// Linux XP2 RVA 0x22404e0
NamedOceanCivilization::NamedOceanCivilization() = default;

// Linux XP2 RVA 0x227e490
// Linux XP2 RVA 0x227e4c0
NamedOceanCivilization::~NamedOceanCivilization() = default;

// Linux XP2 RVA 0x231d220
void NamedOceanCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
