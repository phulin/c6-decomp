#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantPlot.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantPlot.cpp.h"

// Linux XP2 RVA 0x236c610
bool GameEffects::Effects::GrantPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c560
bool GrantPlot::Apply(GameEffects::UnitReference object) {
    auto &player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    const auto *map = GameCore::Context::Globals::GetMap();
    const auto *plot = object->GetPlot();
    if (map && plot) {
        auto &cities = player.GetCities();
        const auto playerID = player.GetID();
        auto *city = cities.FindClosest(plot, true, playerID);
        if (city) {
            auto &culture = city->EditCulture();
            culture.AnnexPlot(plot->GetLocation());
        }
    }
    return false;
}

// Linux XP2 RVA 0x236c540
const char * GrantPlot::GetTypeName() { return "EFFECT_GRANT_PLOT"; }

// Linux XP2 RVA 0x236c550
void GrantPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236c600
bool GrantPlot::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>> autoregGrantPlot;
}
