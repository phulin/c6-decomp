#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Effects/AdjustAccumulatingBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1510
const char * AdjustAccumulatingBonus::GetTypeName() { return "EFFECT_ADJUST_ACCUMULATING_BONUS"; }

// Linux XP2 RVA 0x23a1520
void AdjustAccumulatingBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1530
bool AdjustAccumulatingBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iIncrement = args.GetNumericValue("Increment", 10).AsInt();
    m_iInterval = args.GetNumericValue("Interval", 10).AsInt();
    const auto bonusType = args.GetStringValue("BonusType", nullptr);
    const auto hash = GameCore::Utilities::MakeHash(bonusType.c_str());
    m_eBonus = GameCore::GovernmentBonusTypes(hash == UINT32_MAX ? 0xc819e0a3u : hash);
    return true;
}

// Linux XP2 RVA 0x23a1670
bool AdjustAccumulatingBonus::Apply(GameEffects::PlayerReference object) { return true; }

// Linux XP2 RVA 0x23a1680
bool AdjustAccumulatingBonus::Remove(GameEffects::PlayerReference object) { return true; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAccumulatingBonus>> autoregAdjustAccumulatingBonus;
}
