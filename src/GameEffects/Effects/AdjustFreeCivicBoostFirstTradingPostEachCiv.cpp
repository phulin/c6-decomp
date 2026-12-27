#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustFreeCivicBoostFirstTradingPostEachCiv.cpp.h"

// Linux XP2 RVA 0x234c6d0
bool GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c5f0
const char * AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c600
void AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c610
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234c690
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeCivicBoostFirstTradingPostEachCiv(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c6b0
bool AdjustFreeCivicBoostFirstTradingPostEachCiv::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeCivicBoostFirstTradingPostEachCiv(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustFreeCivicBoostFirstTradingPostEachCiv.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>> autoregAdjustFreeCivicBoostFirstTradingPostEachCiv;
}
