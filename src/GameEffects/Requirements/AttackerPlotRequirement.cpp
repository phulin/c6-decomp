#include "GameEffects/Requirements/AttackerPlotRequirement.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2374b10
GameEffects::RequirementState AttackerPlotRequirement::Test() {
    const auto* plot = GetPlot();
    return plot ? TestPlot(plot) : GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23744f0
// Linux XP2 RVA 0x2374920
AttackerPlotRequirement::~AttackerPlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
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
        m_UnitMovedEventHandle = parameters.GameEffects.GetSignals().OnUnitMoved.Subscribe(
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
