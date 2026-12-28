#include "GameEffects/Requirements/PlotUnitEmbarked.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "Types/Vector.inl"
#include "au/GameEffects/Requirements/PlotUnitEmbarked.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c8db0
void PlotUnitEmbarked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c8e70
// Linux XP2 RVA 0x23c8ed0
PlotUnitEmbarked::~PlotUnitEmbarked() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c8da0
const char* PlotUnitEmbarked::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_EMBARKED";
}

// Linux XP2 RVA 0x23c8dc0
bool PlotUnitEmbarked::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2419010
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23c8ef0
RequirementState PlotUnitEmbarked::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (plot) {
        if (plot->GetUnitCount() > 0) {
            const auto* pMap = GameCore::Context::Globals::GetMap();
            auto plotUnits = pMap->GetUnits().GetUnits(plot->GetLocation(), -1);
            for (auto& unitId : plotUnits) {
                const auto* unit = GameCore::Unit::CManager::GetUnit(unitId);
                if (unit->IsEmbarked())
                    return RequirementState::Met;
            }
            return RequirementState::NotMet;
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23c8fd0
void PlotUnitEmbarked::OnUnitMoved(
    GameCore::Unit::Instance*,
    const GameCore::PlotCoord&,
    const GameCore::PlotCoord&) {
    const auto* view = GetSubject()->QueryInterface<GameEffects::IPlotInterface>();
    if (!view) return;

    const auto* plot = view->GetPlot();
    if (!plot || plot->GetUnitCount() <= 0 || !plot->IsWater()) return;
    if (view->GetPlotIndex() == plot->GetIndex()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotUnitEmbarked.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitEmbarked>> autoregPlotUnitEmbarked;
}
