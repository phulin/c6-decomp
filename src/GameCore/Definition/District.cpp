#include "GameCore/Definition/DistrictTravel.inl"
#include "GameCore/Definition/DistrictPlacement.inl"
#include "GameCore/Definition/DistrictTypeHash.inl"
#include "GameCore/Definition/DistrictOnePerCity.inl"
#include "GameCore/Definition/DistrictValue.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/District.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District.cpp.h"





























































































namespace GameCore::Definition {







// Linux XP2 RVA 0x21f4860
void District::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}



// Linux XP2 RVA 0x21f4910
void District::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}









// Linux XP2 RVA 0x21f4a60
void District::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f4ad0
void District::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21f4b40
void District::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}



















// Linux XP2 RVA 0x227ad20
// Linux XP2 RVA 0x227ae70





























































} // namespace GameCore::Definition

namespace GameCore::Definition {

void District::SetPlunderType(const char * plunderType) {
    if (plunderType) {
        m_PlunderType = plunderType;
        m_PlunderTypeHash = GameCore::Utilities::MakeHash(plunderType);
    } else {
        m_PlunderType.Empty();
        m_PlunderTypeHash = 0;
    }
}

} // namespace GameCore::Definition
