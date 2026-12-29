#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEnterForeignLands.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnterForeignLands>> autoregAdjustUnitEnterForeignLands;
}
