#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityRoadToCapital.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityRoadToCapital>> autoregGrantCityRoadToCapital;
}
