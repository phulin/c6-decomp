#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreShores.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitIgnoreShores.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358b30
const char * AdjustUnitIgnoreShores::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_SHORES"; }

// Linux XP2 RVA 0x2358b40
void AdjustUnitIgnoreShores::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358b50
bool AdjustUnitIgnoreShores::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358bb0
bool AdjustUnitIgnoreShores::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreShores(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x2358bd0
bool AdjustUnitIgnoreShores::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreShores(!m_Ignore);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreShores>> autoregAdjustUnitIgnoreShores;
}
