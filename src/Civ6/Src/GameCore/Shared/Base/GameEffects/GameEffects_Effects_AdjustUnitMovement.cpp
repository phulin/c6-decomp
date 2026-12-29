#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMovement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitMovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359990
const char * AdjustUnitMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23599b0
bool AdjustUnitMovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2359a30
bool AdjustUnitMovement::Apply(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeExtraMoves(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2359a50
bool AdjustUnitMovement::Remove(GameEffects::UnitReference object) {
    object->EditMovementModifiers().ChangeExtraMoves(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMovement>> autoregAdjustUnitMovement;
}
