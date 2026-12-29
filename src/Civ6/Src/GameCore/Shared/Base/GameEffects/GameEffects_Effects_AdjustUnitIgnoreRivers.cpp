#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitIgnoreRivers.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitIgnoreRivers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358a40
const char * AdjustUnitIgnoreRivers::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_RIVERS"; }

// Linux XP2 RVA 0x2358a50
void AdjustUnitIgnoreRivers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358a60
bool AdjustUnitIgnoreRivers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreRivers>> autoregAdjustUnitIgnoreRivers;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358ad0
bool AdjustUnitIgnoreRivers::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreRivers(m_Ignore != 0);
    return true;
}

// Linux XP2 RVA 0x2358b00
bool AdjustUnitIgnoreRivers::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetIgnoreRivers(m_Ignore == 0);
    return true;
}

} // namespace GameEffects::Effects
