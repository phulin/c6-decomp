#include "GameEffects/Effects/AdjustFreeTechBoostFirstTradingPostEachCiv.hpp"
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

// Linux XP2 RVA 0x234c8b0
bool GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c7d0
const char * AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
