#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AddMountainPortal.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc990
const char * AddMountainPortal::GetTypeName() { return "EFFECT_MOUNTAIN_PORTAL"; }

// Linux XP2 RVA 0x23cc9a0
void AddMountainPortal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cc9b0
bool AddMountainPortal::Apply(const ModifierObjectReference & object, int) {
    const auto * plot = object->QueryInterface<IPlotInterface>();
    if (plot) {

    const auto source = plot->GetPlotLocation();
    const auto & map = GameCore::Map::GetInstance();
    // Linux XP2 RVA 0x23cca70
    // Linux XP2 RVA 0x2419a50
    // Linux XP2 RVA 0x2419a70
    auto visit = [source](const GameCore::Map::Plot::Instance * plot) {
        if (plot->IsMountain() || plot->IsWater()) return;
        const auto location = plot->GetLocation();
        GameCore::Map::Route::Manager::Edit().AddPortalAtPlot(location, source);
    };
    map.IterateNeighbors(plot->GetPlotLocation(), 1, visit);
    }
    return false;
}

// Linux XP2 RVA 0x23ccac0
bool AddMountainPortal::Remove(const ModifierObjectReference & object, int) {
    const auto * plot = object->QueryInterface<IPlotInterface>();
    if (plot) {

    const auto source = plot->GetPlotLocation();
    const auto & map = GameCore::Map::GetInstance();
    // Linux XP2 RVA 0x23ccb80
    // Linux XP2 RVA 0x2419ba0
    // Linux XP2 RVA 0x2419bc0
    auto visit = [source](const GameCore::Map::Plot::Instance * plot) {
        if (plot->IsMountain()) return;
        const auto location = plot->GetLocation();
        GameCore::Map::Route::Manager::Edit().RemovePortalAtPlot(location, source);
    };
    map.IterateNeighbors(plot->GetPlotLocation(), 1, visit);
    }
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddMountainPortal>> autoregAddMountainPortal;
}
