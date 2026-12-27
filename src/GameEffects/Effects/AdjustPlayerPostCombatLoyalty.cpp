#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerPostCombatLoyalty.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerPostCombatLoyalty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7a90
const char * AdjustPlayerPostCombatLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_COMBAT_LOYALTY"; }

// Linux XP2 RVA 0x23a7aa0
void AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerPostCombatLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post combat city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
    info.Argument("AdditionalGoldenAge")
        .Description("Adds an additional amount against targets in a golden age")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23a7b80
bool AdjustPlayerPostCombatLoyalty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    m_bAffectLocal = args.GetBooleanValue("AffectLocal", true);
    m_iAdditionalGoldenAge = args.GetNumericValue("AdditionalGoldenAge", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerPostCombatLoyalty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostCombatLoyalty>> autoregAdjustPlayerPostCombatLoyalty;
}
