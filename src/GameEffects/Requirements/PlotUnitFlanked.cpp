#include "GameEffects/Requirements/PlotUnitFlanked.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/IInstance.inl"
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
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "Types/Vector.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotUnitFlanked.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotUnitFlanked>> autoregPlotUnitFlanked;
}
