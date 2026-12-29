#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasAbility>> autoregUnitHasAbility;
}
