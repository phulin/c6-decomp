#include "FixedPointT.inl"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustUnitWaterProtection.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitWaterProtection.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWaterProtection>> autoregAdjustUnitWaterProtection;
}
