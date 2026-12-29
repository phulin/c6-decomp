#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitInFormation.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "au/GameEffects/Requirements/UnitInFormation.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2397390
void UnitInFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2397460
// Linux XP2 RVA 0x23974c0
UnitInFormation::~UnitInFormation() {
    m_OnUnitFormationChangedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2397380
const char* UnitInFormation::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_FORMATION";
}

// Linux XP2 RVA 0x2397530
void UnitInFormation::OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

// Linux XP2 RVA 0x23973a0
bool UnitInFormation::OnInitialize(const RequirementParameters& parameters) {
    if (!GetSubject()->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitFormationChangedEventHandle = signals.OnUnitFormationChanged.Subscribe(
        // Linux XP2 RVA 0x2409ad0
        [this](const GameCore::Unit::Instance* pUnit) {
            OnUnitFormationChanged(pUnit);
        });
    return true;
}

// Linux XP2 RVA 0x23974e0
RequirementState UnitInFormation::Test() {
    const auto* view = GetContext()->TryQueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NotMet;
    const auto* unit = view->GetUnit();
    if (!unit) return RequirementState::NotMet;
    const auto* formation = unit->GetFormation();
    if (formation && formation->GetUnitCount() > 1) return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInFormation>> autoregUnitInFormation;
}
