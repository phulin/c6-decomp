#include "GameEffects/Effects/AdjustFreeCivicBoostFirstTradingPostEachCiv.hpp"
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
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x234c6d0
bool GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c5f0
const char * AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
