#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Policy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Policy.cpp.h"















namespace GameCore::Definition {







// Linux XP2 RVA 0x2205320
void Policy::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}





// Linux XP2 RVA 0x22053c0
void Policy::SetPolicyType(const char * policyType) {
    if (policyType) {
        m_PolicyType = policyType;
        m_PolicyTypeHash = GameCore::Utilities::MakeHash(policyType);
    } else {
        m_PolicyType.Empty();
        m_PolicyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2205400
void Policy::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205460
void Policy::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

























} // namespace GameCore::Definition
