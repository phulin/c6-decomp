#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotUnitFlanked.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/GameEffects/Requirements/PlotUnitFlanked.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390080
void PlotUnitFlanked::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2390140
// Linux XP2 RVA 0x23901a0
PlotUnitFlanked::~PlotUnitFlanked() {
    m_OnUnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2390070
const char* PlotUnitFlanked::GetTypeName() {
    return "REQUIREMENT_PLOT_UNIT_FLANKED";
}

// Linux XP2 RVA 0x2390090
bool PlotUnitFlanked::PlotRequirement_OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnUnitMovedEventHandle = signals.OnUnitMoved.Subscribe(
        // Linux XP2 RVA 0x2407820
        [this](GameCore::Unit::Instance* pUnit, const GameCore::PlotCoord& from, const GameCore::PlotCoord& to) {
            OnUnitMoved(pUnit, from, to);
        });
    return true;
}

// Linux XP2 RVA 0x23901c0
RequirementState PlotUnitFlanked::TestPlot(const GameCore::Map::Plot::Instance*) {
    const auto& context = GetContext();
    auto* plotInterface = context->QueryInterface<IPlotInterface>();
    if (plotInterface) {
        const auto* player = context->QueryInterface<IPlayerInterface>()->GetPlayer();
        if (player) {
            (void)player->GetID();
            const auto* map = GameCore::Context::Globals::GetMap();
            const auto location = plotInterface->GetPlotLocation();
            const auto& unitContainer = map->GetUnits();
            unsigned layerID = 0;
            auto unitIDs = map->GetUnits().GetUnits(location, layerID);

            for (auto& unitID : unitIDs) {
                const auto* unit = GameCore::Unit::CManager::GetUnit(unitID);
                int enemyCount = 0;
                for (int direction = 0; direction < 6; ++direction) {
                    const auto* const adjacent = map->GetAdjacentPlot(
                        location, static_cast<GameCore::DirectionTypes>(direction));
                    if (adjacent) {
                        const auto& adjacentUnitIDs = unitContainer.GetUnits(adjacent->GetLocation(), layerID);
                        for (auto itr = adjacentUnitIDs.begin(); itr != adjacentUnitIDs.end(); ++itr) {
                            if (itr->IsValid()) {
                                const auto* adjacentUnit = GameCore::Unit::CManager::GetUnit(*itr);
                                if (adjacentUnit && adjacentUnit->IsCombat() && !adjacentUnit->IsDelayedDeath()) {
                                    if (adjacentUnit->GetOwner() != unit->GetOwner()) ++enemyCount;
                                }
                            }
                        }
                    }
                }
                if (enemyCount >= 2) return RequirementState::Met;
            }
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23903e0
void PlotUnitFlanked::OnUnitMoved(
    GameCore::Unit::Instance*, const GameCore::PlotCoord&, const GameCore::PlotCoord&) {
    const auto* plotInterface = GetSubject()->QueryInterface<IPlotInterface>();
    if (!plotInterface) return;
    const auto* plot = plotInterface->GetPlot();
    if (!plot) return;
    if (plot->GetUnitCount() <= 0) return;
    if (!plot->IsWater()) return;
    if (plotInterface->GetPlotIndex() != plot->GetIndex()) return;
    Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitFlanked>> autoregPlotUnitFlanked;
}
