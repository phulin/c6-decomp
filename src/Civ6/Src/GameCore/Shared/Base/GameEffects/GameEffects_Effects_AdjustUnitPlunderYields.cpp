#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPlunderYields.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPlunderYields.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a050
const char * AdjustUnitPlunderYields::GetTypeName() { return "EFFECT_ADJUST_UNIT_PLUNDER_YIELDS"; }

// Linux XP2 RVA 0x235a060
void AdjustUnitPlunderYields::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a070
bool AdjustUnitPlunderYields::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235a0f0
bool AdjustUnitPlunderYields::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePlunderYieldModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x235a110
bool AdjustUnitPlunderYields::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangePlunderYieldModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>> autoregAdjustUnitPlunderYields;
}
