#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAnyoneTradeToFavor.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAnyoneTradeToFavor>> autoregAdjustAnyoneTradeToFavor;
}
