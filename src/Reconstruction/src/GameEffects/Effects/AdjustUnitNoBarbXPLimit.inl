#include "Reconstruction/inc/GameEffects/Effects/AdjustUnitNoBarbXPLimit.hpp"

namespace GameEffects::Effects {

// Windows XP2 RVA 0x7f6420
const char * AdjustUnitNoBarbXPLimit::GetTypeName() { return "EFFECT_ADJUST_UNIT_NO_BARB_XP_LIMIT"; }

void AdjustUnitNoBarbXPLimit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Windows XP2 RVA 0x8f3a40
bool AdjustUnitNoBarbXPLimit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bNoLimit = args.GetBooleanValue("NoLimit", false);
    return true;
}

// Windows XP2 RVA 0x8f4100
bool AdjustUnitNoBarbXPLimit::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().m_bNoBarbXPLimit = m_bNoLimit;
    return true;
}

// Windows XP2 RVA 0x8f49f0
bool AdjustUnitNoBarbXPLimit::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().m_bNoBarbXPLimit = !m_bNoLimit;
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoBarbXPLimit>> autoregAdjustUnitNoBarbXPLimit;
}
