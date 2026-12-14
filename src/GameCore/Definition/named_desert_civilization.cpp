#include "GameCore/Definition/named_desert_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203880
void NamedDesertCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x22038a0
void NamedDesertCivilization::SetNamedDesertType(const char* namedDesertType) {
    m_NamedDesertType = namedDesertType ? namedDesertType : "";
}

// Linux XP2 RVA 0x223fb80
NamedDesertCivilization::NamedDesertCivilization() = default;

// Linux XP2 RVA 0x227e280
// Linux XP2 RVA 0x227e2b0
NamedDesertCivilization::~NamedDesertCivilization() = default;

// Linux XP2 RVA 0x231d130
void NamedDesertCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
