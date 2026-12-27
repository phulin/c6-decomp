#include "String/BasicT.inl"
#include "GameCore/Definition/CivilizationHash.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/CivilizationAccess.inl"
#include "GameCore/Definition/Civilization.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Civilization.cpp.h"











namespace GameCore::Definition {







// Linux XP2 RVA 0x21ef990
void Civilization::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ef9f0
void Civilization::SetEthnicity(const char * ethnicity) {
    if (ethnicity) m_Ethnicity = ethnicity;
    else m_Ethnicity.Clear();
}















// Linux XP2 RVA 0x2279d90
// Linux XP2 RVA 0x2279e40
Civilization::~Civilization() = default;



















} // namespace GameCore::Definition
