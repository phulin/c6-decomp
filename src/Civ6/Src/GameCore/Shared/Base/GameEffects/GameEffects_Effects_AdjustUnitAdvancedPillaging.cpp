#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitAdvancedPillaging.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitAdvancedPillaging>> autoregAdjustUnitAdvancedPillaging;
}
