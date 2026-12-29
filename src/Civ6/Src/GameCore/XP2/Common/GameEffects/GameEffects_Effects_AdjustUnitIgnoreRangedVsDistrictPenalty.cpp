#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitIgnoreRangedVsDistrictPenalty.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>> autoregAdjustUnitIgnoreRangedVsDistrictPenalty;
}

#ifdef _WIN32
#include "Reconstruction/src/GameEffects/Effects/AdjustUnitNoBarbXPLimit.inl"
#endif
