#include "GameEffects/Effects/GrantCityRoadToCapital.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCityRoadToCapital.cpp.h"

// Linux XP2 RVA 0x2369d50
bool GameEffects::Effects::GrantCityRoadToCapital::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369cb0
const char * GrantCityRoadToCapital::GetTypeName() { return "EFFECT_GRANT_CITY_ROAD_TO_CAPITAL"; }

// Linux XP2 RVA 0x2369cc0
void GrantCityRoadToCapital::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369cd0
bool GrantCityRoadToCapital::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & player = GameCore::Context::Globals::EditPlayer(object->GetOwner());
    GameCore::Map::Instance * map = GameCore::Context::Globals::EditMap();
    if (map) {
        GameCore::City::Instance * capital = player.GetCities().GetCapitalCity();
        if (capital) {
            map->GetRouteBuilder().PlaceRouteForPlayer(object, capital, object->GetOwner());
        }
    }
    return false;
}

// Linux XP2 RVA 0x2369d40
bool GrantCityRoadToCapital::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantCityRoadToCapital.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>> autoregGrantCityRoadToCapital;
}
