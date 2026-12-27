#include "GameEffects/Effects/GrantCityTradingPost.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCityTradingPost.cpp.h"

// Linux XP2 RVA 0x2369dd0
bool GameEffects::Effects::GrantCityTradingPost::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369d60
const char * GrantCityTradingPost::GetTypeName() { return "EFFECT_GRANT_CITY_TRADING_POST"; }

// Linux XP2 RVA 0x2369d70
void GrantCityTradingPost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369dc0
bool GrantCityTradingPost::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantCityTradingPost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityTradingPost>> autoregGrantCityTradingPost;
}
