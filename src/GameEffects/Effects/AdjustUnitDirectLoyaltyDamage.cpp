#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9350
const char * AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeDirectLoyaltyDamage(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeDirectLoyaltyDamage(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>> autoregAdjustUnitDirectLoyaltyDamage;
}
