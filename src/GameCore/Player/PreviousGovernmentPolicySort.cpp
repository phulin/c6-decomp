#include "GameCore/Player/PreviousGovernmentPolicySort.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/PolicyReference.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "au/GameCore/Player/PreviousGovernmentPolicySort.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a9aed0
bool PreviousGovernmentPolicySort::operator()(const GovernmentSlot & a, const GovernmentSlot & b) {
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

} // namespace GameCore::Player
