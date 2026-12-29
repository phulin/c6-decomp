#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitIgnoreRangedVsDistrictPenalty.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>> autoregAdjustUnitIgnoreRangedVsDistrictPenalty;
}

#ifdef _WIN32

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"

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

namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitNoBarbXPLimit>> autoregAdjustUnitNoBarbXPLimit;
}

#endif
