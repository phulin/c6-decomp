#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameEffects/Effects/AdjustUnitEnterForeignLands.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitEnterForeignLands.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357040
const char * AdjustUnitEnterForeignLands::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENTER_FOREIGN_LANDS"; }

// Linux XP2 RVA 0x2357050
void AdjustUnitEnterForeignLands::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2357060
bool AdjustUnitEnterForeignLands::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enter = args.GetBooleanValue("Enter", false);
    return true;
}

// Linux XP2 RVA 0x23570c0
bool AdjustUnitEnterForeignLands::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetEnterForeignLands(m_Enter);
    return true;
}

// Linux XP2 RVA 0x23570e0
bool AdjustUnitEnterForeignLands::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetEnterForeignLands(!m_Enter);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnterForeignLands.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>> autoregAdjustUnitEnterForeignLands;
}
