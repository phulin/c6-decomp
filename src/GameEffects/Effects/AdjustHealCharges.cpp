#include "FixedPointT.inl"
#include "GameCore/Unit/Religion.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustHealCharges.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustHealCharges.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d540
const char * AdjustHealCharges::GetTypeName() { return "EFFECT_ADJUST_HEAL_CHARGES"; }

// Linux XP2 RVA 0x234d550
void AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234d560
bool AdjustHealCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234d5e0
bool AdjustHealCharges::Apply(GameEffects::UnitReference object) {
    object->EditReligion().ChangeReligiousHealCharges(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234d600
bool AdjustHealCharges::Remove(GameEffects::UnitReference object) {
    object->EditReligion().ChangeReligiousHealCharges(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustHealCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustHealCharges>> autoregAdjustHealCharges;
}
