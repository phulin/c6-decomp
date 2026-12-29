#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AttackerPlotRequirement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374b10
GameEffects::RequirementState AttackerPlotRequirement::Test() {
    const auto* plot = GetPlot();
    return plot ? TestPlot(plot) : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x2374b00
bool AttackerPlotRequirement::AttackerPlotRequirement_OnInitialize(const RequirementParameters&) {
    return true;
}

// Linux XP2 RVA 0x2374960
const GameCore::Map::Plot::Instance* AttackerPlotRequirement::GetPlot() const {
    const auto* view = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
    if (!view) return nullptr;

    const auto* combat = view->GetCombat();
    if (combat->AttackingUnit) return combat->AttackingUnit->GetPlot();
    if (combat->AttackingDistrict) return combat->AttackingDistrict->GetPlot();
    return nullptr;
}

// Linux XP2 RVA 0x23749a0
bool AttackerPlotRequirement::OnInitialize(const RequirementParameters& parameters) {
    const auto* view = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
    if (view && view->GetCombat()->AttackingUnit) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_UnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
            GameCore::Message::Slot(this, &AttackerPlotRequirement::OnUnitMoved));
    }
    return AttackerPlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x2374a70
void AttackerPlotRequirement::OnUnitMoved(
    GameCore::Unit::Instance* unit,
    const GameCore::PlotCoord&,
    const GameCore::PlotCoord&) {
    if (!unit) return;

    const auto* view = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
    if (!view) return;

    const auto* attacker = view->GetCombat()->AttackingUnit;
    if (attacker && attacker->GetComponentID() == unit->GetComponentID()) SetState(true);
}

// Linux XP2 RVA 0x2374930
bool AttackerPlotRequirement::IsFixedPlot() {
    const auto* view = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
    if (view) {
        if (view->GetCombat()->AttackingDistrict) return true;
    }
    return false;
}

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

AttackerPlotRequirement::~AttackerPlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
