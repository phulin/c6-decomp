#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitWaterProtection.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitWaterProtection.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c130
const char * AdjustUnitWaterProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WATER_DAMAGE_PROTECTION"; }

// Linux XP2 RVA 0x235c140
void AdjustUnitWaterProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustUnitWaterProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to water damage");
    info.Argument("WaterDamage")
        .Description("The integer percent value of resistance to damage from water")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x235c1a0
bool AdjustUnitWaterProtection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iWaterResistance = args.GetNumericValue("WaterDamage", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235c220
bool AdjustUnitWaterProtection::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWaterDamageResistance(m_iWaterResistance);
    return true;
}

// Linux XP2 RVA 0x235c240
bool AdjustUnitWaterProtection::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWaterDamageResistance(static_cast<int>(0u - m_iWaterResistance));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>> autoregAdjustUnitWaterProtection;
}
