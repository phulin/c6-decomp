#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Government.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "au/GameCore/Definition/Government.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x227c4d0
// Linux XP2 RVA 0x227c560
Government::~Government() = default;























// Linux XP2 RVA 0x21fa9e0
void Government::SetGovernmentType(const char * governmentType) {
    if (governmentType) m_GovernmentType = governmentType;
    else m_GovernmentType.Empty();
    m_GovernmentTypeHash = governmentType ? GameCore::Utilities::MakeHash(governmentType) : 0;
}























// Linux XP2 RVA 0x21faa60
void Government::SetPolicyToUnlock(const char * policyToUnlock) {
    if (policyToUnlock) m_PolicyToUnlock = ::String::Basic(policyToUnlock);
    else m_PolicyToUnlock.Clear();
}

// Linux XP2 RVA 0x21faac0
void Government::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}



// Linux XP2 RVA 0x21fab20
void Government::SetTier(const char * tier) {
    if (tier) m_Tier = ::String::Basic(tier);
    else m_Tier.Clear();
}















} // namespace GameCore::Definition
