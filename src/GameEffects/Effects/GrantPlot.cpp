#include "GameEffects/Effects/GrantPlot.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPlot.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlot>> autoregGrantPlot;
}
