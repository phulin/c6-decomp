#include "GameEffects/Requirements/UnitHasAbility.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396cb0
void UnitHasAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396e30
// Linux XP2 RVA 0x2396eb0
UnitHasAbility::~UnitHasAbility() {
    m_OnUnitAbilityEarnedHandle.Unsubscribe();
    m_OnUnitAbilityRevokedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2396ca0
const char* UnitHasAbility::GetTypeName() {
    return "REQUIREMENT_UNIT_HAS_ABILITY";
}

// Linux XP2 RVA 0x2396ed0
RequirementState UnitHasAbility::Test() {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (view) {
        const auto* unit = view->GetUnit();
        if (unit && unit->HasAbility(m_AbilityType))
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
