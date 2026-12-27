#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/UnitAbility.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitAbility.cpp.h"

















namespace GameCore::Definition {



// Linux XP2 RVA 0x221c1a0
void UnitAbility::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221c200
void UnitAbility::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x221c260
void UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
        m_UnitAbilityTypeHash = GameCore::Utilities::MakeHash(unitAbilityType);
    } else {
        m_UnitAbilityType.Empty();
        m_UnitAbilityTypeHash = 0;
    }
}











} // namespace GameCore::Definition
