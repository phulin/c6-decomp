#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitWMDProtection.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitWMDProtection.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235bf30
const char * AdjustUnitWMDProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WMD_PROTECTION"; }

// Linux XP2 RVA 0x235bf40
void AdjustUnitWMDProtection::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustUnitWMDProtection");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to WMD detonations and subsequent fallout");
    info.Argument("Blast")
        .Description("The integer percent value of resistance to damage from a WMD blast.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("Fallout")
        .Description("The integer percent value of resistance to damage from WMD fallout.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x235bfe0
bool AdjustUnitWMDProtection::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iBlastResistance = args.GetNumericValue("Blast", 0).AsInt();
    m_iFalloutResistance = args.GetNumericValue("Fallout", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>> autoregAdjustUnitWMDProtection;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c0b0
bool AdjustUnitWMDProtection::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWMDBlastResistance(m_iBlastResistance);
    object->EditCombatModifiers().ChangeWMDFalloutResistance(m_iFalloutResistance);
    return true;
}

// Linux XP2 RVA 0x235c0f0
bool AdjustUnitWMDProtection::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeWMDBlastResistance(-m_iBlastResistance);
    object->EditCombatModifiers().ChangeWMDFalloutResistance(-m_iFalloutResistance);
    return true;
}

} // namespace GameEffects::Effects
