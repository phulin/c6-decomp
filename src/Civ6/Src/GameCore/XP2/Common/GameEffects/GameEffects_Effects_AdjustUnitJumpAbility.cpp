#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitJumpAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitJumpAbility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8210
const char * AdjustUnitJumpAbility::GetTypeName() { return "EFFECT_ADJUST_UNIT_JUMP_ABILITY"; }

// Linux XP2 RVA 0x23d8220
void AdjustUnitJumpAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8230
bool AdjustUnitJumpAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iJumpRange = args.GetNumericValue("Range", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d82b0
bool AdjustUnitJumpAbility::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetJumpRange(m_iJumpRange);
    return true;
}

// Linux XP2 RVA 0x23d82d0
bool AdjustUnitJumpAbility::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().SetJumpRange(!m_iJumpRange);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitJumpAbility>> autoregAdjustUnitJumpAbility;
}
