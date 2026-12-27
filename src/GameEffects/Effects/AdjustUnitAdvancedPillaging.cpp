#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustUnitAdvancedPillaging.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitAdvancedPillaging.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355260
const char * AdjustUnitAdvancedPillaging::GetTypeName() { return "EFFECT_ADJUST_UNIT_ADVANCED_PILLAGING"; }

// Linux XP2 RVA 0x2355270
void AdjustUnitAdvancedPillaging::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355280
bool AdjustUnitAdvancedPillaging::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UseAdvancedPillaging = args.GetBooleanValue("UseAdvancedPillaging", false);
    return true;
}

// Linux XP2 RVA 0x23552e0
bool AdjustUnitAdvancedPillaging::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetAdvancedPillaging(m_UseAdvancedPillaging);
    return true;
}

// Linux XP2 RVA 0x2355300
bool AdjustUnitAdvancedPillaging::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetAdvancedPillaging(!m_UseAdvancedPillaging);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitAdvancedPillaging.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>> autoregAdjustUnitAdvancedPillaging;
}
