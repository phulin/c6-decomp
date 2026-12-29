#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerImmediateTradingPost.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerImmediateTradingPost>> autoregAdjustPlayerImmediateTradingPost;
}
