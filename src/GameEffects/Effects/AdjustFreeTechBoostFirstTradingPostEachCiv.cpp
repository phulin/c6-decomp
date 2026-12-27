#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustFreeTechBoostFirstTradingPostEachCiv.cpp.h"

// Linux XP2 RVA 0x234c8b0
bool GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c7d0
const char * AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c7f0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234c870
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeTechBoostFirstTradingPostEachCiv(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c890
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeTechBoostFirstTradingPostEachCiv(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustFreeTechBoostFirstTradingPostEachCiv.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>> autoregAdjustFreeTechBoostFirstTradingPostEachCiv;
}
