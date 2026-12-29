#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitParadropAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitParadropAbility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a95f0
const char * AdjustUnitParadropAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_PARADROP_ABILITY"; }

// Linux XP2 RVA 0x23a9600
void AdjustUnitParadropAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9610
bool AdjustUnitParadropAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_CanParadrop = args.GetBooleanValue("CanDrop", false);
    return true;
}

// Linux XP2 RVA 0x23a9670
bool AdjustUnitParadropAbility::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetCanParadrop(m_CanParadrop);
    return true;
}

// Linux XP2 RVA 0x23a9690
bool AdjustUnitParadropAbility::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetCanParadrop(!m_CanParadrop);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitParadropAbility>> autoregAdjustUnitParadropAbility;
}
