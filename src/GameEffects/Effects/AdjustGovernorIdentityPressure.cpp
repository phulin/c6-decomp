#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustGovernorIdentityPressure.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustGovernorIdentityPressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5120
const char * AdjustGovernorIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a5130
void AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustGovernorIdentityPressure");
    info.SubjectInterface<GameEffects::IGovernorInterface>();
    info.Description("Game Effect for adjusting the external domestic and foreign identity pressure strengths of a Governor.");
    info.Argument("Amount")
        .Description("The delta amount of pressure to modify the strength.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("DomesticCities")
        .Description("If true, the effect will apply the value to the Governor's external domestic pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply the value to the Governor's external foreign pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply only once per")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// Linux XP2 RVA 0x23a5250
bool AdjustGovernorIdentityPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    m_OncePerCity = args.GetBooleanValue("OncePerCity", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernorIdentityPressure.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>> autoregAdjustGovernorIdentityPressure;
}
