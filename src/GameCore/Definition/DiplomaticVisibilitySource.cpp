#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticVisibilitySource.cpp.h"































namespace GameCore::Definition {







// Linux XP2 RVA 0x21f4020
void DiplomaticVisibilitySource::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21f4080
void DiplomaticVisibilitySource::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f40e0
void DiplomaticVisibilitySource::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x21f4140
void DiplomaticVisibilitySource::SetVisibilitySourceType(const char * visibilitySourceType) {
    if (visibilitySourceType) {
        m_VisibilitySourceType = visibilitySourceType;
        m_VisibilitySourceTypeHash = GameCore::Utilities::MakeHash(visibilitySourceType);
    } else {
        m_VisibilitySourceType.Empty();
        m_VisibilitySourceTypeHash = 0;
    }
}









// Linux XP2 RVA 0x231b9a0
const char * DiplomaticVisibilitySource::GetTypeName() const { return m_VisibilitySourceType.c_str(); }











} // namespace GameCore::Definition
