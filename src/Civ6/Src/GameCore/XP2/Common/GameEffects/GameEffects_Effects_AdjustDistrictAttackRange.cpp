#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustDistrictAttackRange.h"
#include "au/GameEffects/Effects/DistrictModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustDistrictAttackRange.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfe00
const char * AdjustDistrictAttackRange::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23cfe10
void AdjustDistrictAttackRange::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cfe20
bool AdjustDistrictAttackRange::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictAttackRange>> autoregAdjustDistrictAttackRange;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfea0
bool AdjustDistrictAttackRange::Apply(GameEffects::DistrictReference object) {
    auto* city = object->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cfed0
bool AdjustDistrictAttackRange::Remove(GameEffects::DistrictReference object) {
    auto* city = object->EditCity();
    if (!city) return false;
    city->EditCombat().ChangeAttackRangeModifier(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
