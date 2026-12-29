#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMilitaryFormation.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitMilitaryFormation.cpp.h"

// Linux XP2 RVA 0x23597e0
bool GameEffects::Effects::AdjustUnitMilitaryFormation::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23596e0
const char * AdjustUnitMilitaryFormation::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_FORMATION"; }

// Linux XP2 RVA 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove(GameEffects::UnitReference object) { return false; }

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("MilitaryFormationType", "NO_MILITARY_FORMATION");
    m_eFormationType = GameCore::Definition::Utility::NameToMilitaryFormationType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMilitaryFormation>> autoregAdjustUnitMilitaryFormation;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23597b0
bool AdjustUnitMilitaryFormation::Apply(GameEffects::UnitReference object) {
    if (!object) return false;
    object->SetMilitaryFormation(m_eFormationType);
    return true;
}

} // namespace GameEffects::Effects
