#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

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

// Linux XP2 RVA 0x238f1d0
RequirementState PlotRequirement::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* plot = view ? view->GetPlot() : nullptr;
    if (!plot) return RequirementState::NotMet;
    const auto result = TestPlot(plot);
    if (!IsFixedPlot()) {
        switch (result) {
        case RequirementState::AlwaysMet:
            return RequirementState::Met;
        case RequirementState::NeverMet:
            return RequirementState::NotMet;
        default:
            break;
        }
    }
    return result;
}

PlotRequirement::~PlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}

} // namespace GameEffects::Requirements
