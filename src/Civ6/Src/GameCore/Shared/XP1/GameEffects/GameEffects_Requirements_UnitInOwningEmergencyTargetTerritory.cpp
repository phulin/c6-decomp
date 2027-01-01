#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_UnitInOwningEmergencyTargetTerritory.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"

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

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9e90
const char* UnitInEmergencyTargetTerritory::GetTypeName() {
    return "REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY";
}

// Linux XP2 RVA 0x23c9ea0
void UnitInEmergencyTargetTerritory::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c9eb0
bool UnitInEmergencyTargetTerritory::OnInitialize(const RequirementParameters& parameters) {
    const auto& subject = GetSubject();
    if (!subject->QueryInterface<IPlotInterface>() || !subject->TryQueryInterface<IUnitInterface>()) return true;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x24195b0
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23c9f80
// Linux XP2 RVA 0x23c9fe0
UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23ca000
RequirementState UnitInEmergencyTargetTerritory::Test() {
    auto& emergencyManager = GameCore::Emergency::Manager::Edit();
    ModifierObjectReferenceList list;
    if (const auto* emergencyInterface = GetContext()->QueryInterface<IEmergencyInterface>()) {
        const auto& emergencyRef = emergencyInterface->GetEmergency();
        auto* pInstance = emergencyManager.EditEmergency(emergencyRef);
        if (pInstance != nullptr) {
            const auto* subjectUnitInterface = GetSubject()->TryQueryInterface<IUnitInterface>();
            if (subjectUnitInterface != nullptr) {
                const auto* pkUnit = subjectUnitInterface->GetUnit();
                const auto* map = GameCore::Context::Globals::GetMap();
                const auto* pkPlot = map->GetPlot(pkUnit->GetLocation());
                if (pkPlot != nullptr) {
                    if (pkUnit->GetOwner() == pkPlot->GetOwner()) return RequirementState::NotMet;
                    if (pkPlot->GetOwner() == pInstance->GetTarget()) return RequirementState::Met;
                    return RequirementState::NotMet;
                }
            }
            return RequirementState::NotMet;
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23ca130
void UnitInEmergencyTargetTerritory::OnUnitMoved(
    GameCore::Unit::Instance * pUnit,
    const GameCore::PlotCoord &,
    const GameCore::PlotCoord &) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitInEmergencyTargetTerritory>> autoregUnitInEmergencyTargetTerritory;

} // namespace
