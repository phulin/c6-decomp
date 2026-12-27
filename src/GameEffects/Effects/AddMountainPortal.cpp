#include "GameEffects/Effects/AddMountainPortal.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddMountainPortal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc990
const char * AddMountainPortal::GetTypeName() { return "EFFECT_MOUNTAIN_PORTAL"; }

// Linux XP2 RVA 0x23cc9a0
void AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cc9b0
bool AddMountainPortal::Apply(const ModifierObjectReference & object, int) {
    const auto * plot = object->QueryInterface<IPlotInterface>();
    if (!plot) return false;

    const auto source = plot->GetPlotLocation();
    const auto & map = GameCore::Map::GetInstance();
    // Linux XP2 RVA 0x23cca70
    // Linux XP2 RVA 0x2419a50
    // Linux XP2 RVA 0x2419a70
    auto visit = [source](const GameCore::Map::Plot::Instance * plot) {
        if (plot->IsMountain() || plot->IsWater()) return;
        auto & routes = GameCore::Map::Route::Manager::Edit();
        routes.AddPortalAtPlot(plot->GetLocation(), source);
    };
    const auto center = plot->GetPlotLocation();
    map.IterateNeighbors(center, 1, visit);
    return false;
}

// Linux XP2 RVA 0x23ccac0
bool AddMountainPortal::Remove(const ModifierObjectReference & object, int) {
    const auto * plot = object->QueryInterface<IPlotInterface>();
    if (!plot) return false;

    const auto source = plot->GetPlotLocation();
    const auto & map = GameCore::Map::GetInstance();
    // Linux XP2 RVA 0x23ccb80
    // Linux XP2 RVA 0x2419ba0
    // Linux XP2 RVA 0x2419bc0
    auto visit = [source](const GameCore::Map::Plot::Instance * plot) {
        if (plot->IsMountain()) return;
        auto & routes = GameCore::Map::Route::Manager::Edit();
        routes.RemovePortalAtPlot(plot->GetLocation(), source);
    };
    const auto center = plot->GetPlotLocation();
    map.IterateNeighbors(center, 1, visit);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddMountainPortal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>> autoregAddMountainPortal;
}
