#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_UnitEmbarked.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameEffects/Requirements/UnitEmbarked.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9c90
void UnitEmbarked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9d60
// Linux XP2 RVA 0x23c9dc0
UnitEmbarked::~UnitEmbarked() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c9c80
const char* UnitEmbarked::GetTypeName() {
    return "REQUIREMENT_UNIT_EMBARKED";
}

// Linux XP2 RVA 0x23c9ca0
bool UnitEmbarked::OnInitialize(const RequirementParameters& parameters) {
    if (!GetSubject()->QueryInterface<IUnitInterface>()) return false;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x24194d0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23c9de0
RequirementState UnitEmbarked::Test() {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (!view) return RequirementState::NeverMet;
    const auto* unit = view->GetUnit();
    if (unit && unit->IsEmbarked()) return RequirementState::Met;
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c9e20
void UnitEmbarked::OnUnitMoved(GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
    const auto* view = GetSubject()->QueryInterface<IUnitInterface>();
    if (view && view->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitEmbarked>> autoregUnitEmbarked;
}
