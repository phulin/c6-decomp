#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerPostPillageLoyalty.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerPostPillageLoyalty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a7d20
const char * AdjustPlayerPostPillageLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_PILLAGE_LOYALTY"; }

// Linux XP2 RVA 0x23a7d30
void AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlayerPostPillageLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post pillage city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23a7dd0
bool AdjustPlayerPostPillageLoyalty::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = args.GetNumericValue("Amount", 0).AsInt();
    m_bAffectLocal = args.GetBooleanValue("AffectLocal", true);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerPostPillageLoyalty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPostPillageLoyalty>> autoregAdjustPlayerPostPillageLoyalty;
}
