#include "GameEffects/Requirements/PlotRequirement.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238f0c0
bool PlotRequirement::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    const auto* unit = GetSubject()->TryQueryInterface<IUnitInterface>();
    m_bFixedPlot = !unit;
    if (unit) {
        m_UnitMovedEventHandle = parameters.GameEffects.GetGameEventHandler().WhenUnitMoves(
            unit->GetUnitComponentId(),
            // Linux XP2 RVA 0x2407320
            [this](GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&) {
                Invalidate();
            });
    }
    return PlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x238f1c0
bool PlotRequirement::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters &) { return true; }

// Linux XP2 RVA 0x2373e70
bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}

// Linux XP2 RVA 0x238f1d0
RequirementState PlotRequirement::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* plot = view ? view->GetPlot() : nullptr;
    if (!plot) return RequirementState::NotMet;
    const auto result = TestPlot(plot);
    if (!IsFixedPlot()) {
        if (result == RequirementState::NeverMet) return RequirementState::NotMet;
        if (result == RequirementState::AlwaysMet) return RequirementState::Met;
    }
    return result;
}

// Linux XP2 RVA 0x238f0b0
// Linux XP2 RVA 0x23f8b20
PlotRequirement::~PlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
