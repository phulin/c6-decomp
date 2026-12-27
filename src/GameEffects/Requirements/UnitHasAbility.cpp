#include "GameEffects/Requirements/UnitHasAbility.hpp"
#include "GameCore/Definition/UnitAbility.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "au/GameEffects/Requirements/UnitHasAbility.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396cb0
void UnitHasAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396cc0
bool UnitHasAbility::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_AbilityType = static_cast<GameCore::UnitAbilityTypes>(arguments.GetDefinitionIndex(
        "UnitAbilityType", GameCore::Definitions::GetUnitAbilityDefinitions(), UINT32_MAX));

    // Linux XP2 RVA 0x2409910
    const auto onUnitAbilityChanged = [this](
        GameCore::Unit::Instance * const & unit,
        GameCore::UnitAbilityTypes ability) {
        OnUnitAbilityChanged(unit, ability);
    };
    m_OnUnitAbilityEarnedHandle = parameters.GameEffects.GetSignals().OnUnitAbilityEarned.Subscribe(
        onUnitAbilityChanged);
    m_OnUnitAbilityRevokedHandle = parameters.GameEffects.GetSignals().OnUnitAbilityRevoked.Subscribe(
        onUnitAbilityChanged);
    return true;
}

// Linux XP2 RVA 0x2396f20
void UnitHasAbility::OnUnitAbilityChanged(
    GameEffects::UnitReference unit,
    GameCore::UnitAbilityTypes ability) {
    const auto * view = GetSubject()->QueryInterface<IUnitInterface>();
    if (!unit || !view) return;

    const auto * subject = view->GetUnit();
    if (subject && subject->GetComponentID() == unit->GetComponentID() &&
        m_AbilityType == ability) {
        Invalidate();
    }
}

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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitHasAbility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>> autoregUnitHasAbility;
}
