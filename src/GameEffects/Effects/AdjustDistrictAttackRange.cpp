#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustDistrictAttackRange.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDistrictAttackRange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfe00
const char * AdjustDistrictAttackRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23cfe10
void AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cfe20
bool AdjustDistrictAttackRange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictAttackRange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>> autoregAdjustDistrictAttackRange;
}
