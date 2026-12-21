#include "GameEffects/Requirements/AttackerPlotRequirement.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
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

// Linux XP2 RVA 0x2374930
bool AttackerPlotRequirement::IsFixedPlot() {
    const auto* view = GetSubject()->TryQueryInterface<IProposedCombatInterface>();
    return view && view->GetCombat()->AttackingDistrict;
}

} // namespace GameEffects::Requirements
