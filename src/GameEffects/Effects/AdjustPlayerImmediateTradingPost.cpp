#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerImmediateTradingPost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a78d0
const char * AdjustPlayerImmediateTradingPost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMMEDIATE_TRADING_POST"; }

// Linux XP2 RVA 0x23a78e0
void AdjustPlayerImmediateTradingPost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a7970
bool AdjustPlayerImmediateTradingPost::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImmediateTradingPost(m_iImmediateTradingPost);
    return true;
}

// Linux XP2 RVA 0x23a7990
bool AdjustPlayerImmediateTradingPost::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeImmediateTradingPost(static_cast<int>(0u - m_iImmediateTradingPost));
    return true;
}

// Linux XP2 RVA 0x23a78f0
bool AdjustPlayerImmediateTradingPost::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iImmediateTradingPost = args.GetNumericValue("ImmediateTradingPost", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>> autoregAdjustPlayerImmediateTradingPost;
}
