#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "FixedPointT.inl"
#include "au/GameEffects/Effects/AdjustBonusRate.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1ee0
const char * AdjustBonusRate::GetTypeName() { return "EFFECT_ADJUST_BONUS_RATE"; }

// Linux XP2 RVA 0x23a1ef0
void AdjustBonusRate::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1f00
bool AdjustBonusRate::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iBonusRate = args.GetNumericValue("BonusRate", 0).AsInt();
    m_eBonus = GameCore::GovernmentBonusTypes(
        GameCore::Utilities::MakeHash(args.GetStringValue("BonusType", "").c_str()));
    return true;
}

// Linux XP2 RVA 0x23a1ff0
bool AdjustBonusRate::Apply(GameEffects::PlayerReference object) { return true; }

// Linux XP2 RVA 0x23a2000
bool AdjustBonusRate::Remove(GameEffects::PlayerReference object) { return true; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustBonusRate.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustBonusRate>> autoregAdjustBonusRate;
}
