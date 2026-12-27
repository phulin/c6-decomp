#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Quest.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Quest.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x2207a00
void Quest::SetInstanceDescription(const char * instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.Clear();
}

// Linux XP2 RVA 0x2207a60
void Quest::SetInstanceName(const char * instanceName) {
    if (instanceName) m_InstanceName = instanceName;
    else m_InstanceName.Clear();
}

// Linux XP2 RVA 0x2207ac0
void Quest::SetInstanceReward(const char * instanceReward) {
    if (instanceReward) m_InstanceReward = instanceReward;
    else m_InstanceReward.Clear();
}

























} // namespace GameCore::Definition
