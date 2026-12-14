#include "GameCore/Definition/named_lake_civilization.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203ad0
void NamedLakeCivilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
}

// Linux XP2 RVA 0x2203af0
void NamedLakeCivilization::SetNamedLakeType(const char* namedLakeType) {
    m_NamedLakeType = namedLakeType ? namedLakeType : "";
}

// Linux XP2 RVA 0x223fea0
NamedLakeCivilization::NamedLakeCivilization() = default;

// Linux XP2 RVA 0x227e330
// Linux XP2 RVA 0x227e360
NamedLakeCivilization::~NamedLakeCivilization() = default;

// Linux XP2 RVA 0x231d180
void NamedLakeCivilization::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
