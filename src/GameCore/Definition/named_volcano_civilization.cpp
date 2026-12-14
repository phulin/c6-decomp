#include "GameCore/Definition/named_volcano_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204660
void NamedVolcanoCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2204680
void NamedVolcanoCivilization::SetNamedVolcanoType(const char* namedVolcanoType) {
    m_NamedVolcanoType = namedVolcanoType ? namedVolcanoType : "";
}

// Linux XP2 RVA 0x2240e40
NamedVolcanoCivilization::NamedVolcanoCivilization() = default;

// Linux XP2 RVA 0x227e6a0
// Linux XP2 RVA 0x227e6d0
NamedVolcanoCivilization::~NamedVolcanoCivilization() = default;

// Linux XP2 RVA 0x231d310
void NamedVolcanoCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
