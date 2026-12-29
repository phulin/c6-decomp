#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotUnitEmbarked.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitEmbarked>> autoregPlotUnitEmbarked;
}
