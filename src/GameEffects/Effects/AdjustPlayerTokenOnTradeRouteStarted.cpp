#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerTokenOnTradeRouteStarted.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTokenOnTradeRouteStarted.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350bd0
const char * AdjustPlayerTokenOnTradeRouteStarted::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_TRADE_ROUTE_STARTED"; }

// Linux XP2 RVA 0x2350be0
void AdjustPlayerTokenOnTradeRouteStarted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2350bf0
bool AdjustPlayerTokenOnTradeRouteStarted::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTokenOnTradeRouteStarted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnTradeRouteStarted>> autoregAdjustPlayerTokenOnTradeRouteStarted;
}
