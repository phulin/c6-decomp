#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreRangedVsDistrictPenalty.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreRangedVsDistrictPenalty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7f40
const char * AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RANGED_VS_DISTRICT_PENALTY"; }

// Linux XP2 RVA 0x23d7f50
void AdjustUnitIgnoreRangedVsDistrictPenalty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d7f60
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bIgnore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23d7fc0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetIgnoreRangedVsDistrictPenalty(m_bIgnore);
    return true;
}

// Linux XP2 RVA 0x23d7fe0
bool AdjustUnitIgnoreRangedVsDistrictPenalty::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetIgnoreRangedVsDistrictPenalty(!m_bIgnore);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreRangedVsDistrictPenalty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>> autoregAdjustUnitIgnoreRangedVsDistrictPenalty;
}

#ifdef _WIN32
#include "GameEffects/Effects/AdjustUnitNoBarbXPLimit.inl"
#endif
