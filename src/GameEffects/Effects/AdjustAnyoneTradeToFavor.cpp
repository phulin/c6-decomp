#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAnyoneTradeToFavor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdbf0
const char * AdjustAnyoneTradeToFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR"; }

// Linux XP2 RVA 0x23cdc00
void AdjustAnyoneTradeToFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cdc10
bool AdjustAnyoneTradeToFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23cdca0
bool AdjustAnyoneTradeToFavor::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeAnyoneTradeToFavor(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cdcc0
bool AdjustAnyoneTradeToFavor::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeAnyoneTradeToFavor(static_cast<int>(0u - m_iAmount));
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>> autoregAdjustAnyoneTradeToFavor;
}
