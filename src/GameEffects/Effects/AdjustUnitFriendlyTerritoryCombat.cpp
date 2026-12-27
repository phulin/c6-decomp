#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryCombat.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitFriendlyTerritoryCombat.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23579f0
const char * AdjustUnitFriendlyTerritoryCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_COMBAT"; }

// Linux XP2 RVA 0x2357a00
void AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357a10
bool AdjustUnitFriendlyTerritoryCombat::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2357a90
bool AdjustUnitFriendlyTerritoryCombat::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeFriendlyTerritoryCombatMod(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2357ab0
bool AdjustUnitFriendlyTerritoryCombat::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeFriendlyTerritoryCombatMod(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryCombat.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>> autoregAdjustUnitFriendlyTerritoryCombat;
}
