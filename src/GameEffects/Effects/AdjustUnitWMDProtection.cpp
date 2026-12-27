#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AdjustUnitWMDProtection.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitWMDProtection.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitWMDProtection>> autoregAdjustUnitWMDProtection;
}
