#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "au/GameCore/Definition/Government.cpp.h"

namespace GameCore::Definition {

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
