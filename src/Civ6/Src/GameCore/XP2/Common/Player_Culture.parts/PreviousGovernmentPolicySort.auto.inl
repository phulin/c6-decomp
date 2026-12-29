#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PreviousGovernmentPolicySort.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
namespace GameCore::Player {
inline bool PreviousGovernmentPolicySort::operator()(const GovernmentSlot & a, const GovernmentSlot & b) {
    if (a.m_ePolicyType == GameCore::PolicyTypes(-1) || b.m_ePolicyType == GameCore::PolicyTypes(-1)) {
        return a.m_ePolicyType > b.m_ePolicyType;
    }

    const auto & kPolicies = GameCore::Definitions::GetPolicyDefinitions();
    const GameCore::Definition::PolicyReference kPolicyA =
        kPolicies.At(static_cast<unsigned int>(a.m_ePolicyType));
    const GameCore::Definition::PolicyReference kPolicyB =
        kPolicies.At(static_cast<unsigned int>(b.m_ePolicyType));
    const GameCore::Definition::Civic * prereqCivicA =
        kPolicyA ? kPolicyA->GetPrereqCivicReference() : nullptr;
    const GameCore::Definition::Civic * prereqCivicB =
        kPolicyB ? kPolicyB->GetPrereqCivicReference() : nullptr;

    if (prereqCivicA != nullptr && prereqCivicB != nullptr) {
        return prereqCivicA->GetCost() > prereqCivicB->GetCost();
    }
    return prereqCivicA != nullptr && prereqCivicB == nullptr;
}
}
