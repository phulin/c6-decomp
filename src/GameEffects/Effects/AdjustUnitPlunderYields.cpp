#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitPlunderYields.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPlunderYields.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPlunderYields>> autoregAdjustUnitPlunderYields;
}
