#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef930
void Civilization::SetAdjective(const char* adjective) {
    m_Adjective = adjective ? adjective : "";
}

// Linux XP2 RVA 0x21ef950
void Civilization::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x21ef990
void Civilization::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ef9f0
void Civilization::SetEthnicity(const char* ethnicity) {
    if (ethnicity) m_Ethnicity = ethnicity;
    else m_Ethnicity.reset();
}

// Linux XP2 RVA 0x21efa50
void Civilization::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21efa70
void Civilization::SetStartingCivilizationLevelType(const char* startingCivilizationLevelType) {
    m_StartingCivilizationLevelType = startingCivilizationLevelType ? startingCivilizationLevelType : "";
}

// Linux XP2 RVA 0x2229950
Civilization::Civilization() = default;

// Linux XP2 RVA 0x2279d90
// Linux XP2 RVA 0x2279e40
Civilization::~Civilization() = default;

// Linux XP2 RVA 0x231b330
void Civilization::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
