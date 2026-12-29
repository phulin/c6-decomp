#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitFriendlyTerritoryCombat.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>> autoregAdjustUnitFriendlyTerritoryCombat;
}
