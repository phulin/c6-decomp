#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitAttackRange.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitAttackRange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23554d0
const char * AdjustUnitAttackRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23554e0
void AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23554f0
bool AdjustUnitAttackRange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2355570
bool AdjustUnitAttackRange::Apply(GameEffects::UnitReference object) {
    object->ChangeAttackRange(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2355590
bool AdjustUnitAttackRange::Remove(GameEffects::UnitReference object) {
    object->ChangeAttackRange(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAttackRange.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAttackRange>> autoregAdjustUnitAttackRange;
}
