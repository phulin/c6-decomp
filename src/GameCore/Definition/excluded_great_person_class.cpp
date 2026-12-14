#include "GameCore/Definition/excluded_great_person_class.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8510
void ExcludedGreatPersonClass::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x21f8530
void ExcludedGreatPersonClass::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x2233290
ExcludedGreatPersonClass::ExcludedGreatPersonClass() = default;

// Linux XP2 RVA 0x227bba0
// Linux XP2 RVA 0x227bbd0
ExcludedGreatPersonClass::~ExcludedGreatPersonClass() = default;

// Linux XP2 RVA 0x231beb0
void ExcludedGreatPersonClass::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
