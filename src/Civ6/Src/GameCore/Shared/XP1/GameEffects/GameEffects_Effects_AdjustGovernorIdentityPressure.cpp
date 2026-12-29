#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustGovernorIdentityPressure.h"
#include "au/GameEffects/Effects/GovernorModifiers.cpp.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorIdentityPressure>> autoregAdjustGovernorIdentityPressure;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(GameEffects::GovernorReference object) {
    if (m_OncePerCity) {
        if (m_DomesticCities) object->EditIdentityPressureDomesticOncePerCity(m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeignOncePerCity(m_Amount);
    } else {
        if (m_DomesticCities) object->EditIdentityPressureDomestic(m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeign(m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(GameEffects::GovernorReference object) {
    if (m_OncePerCity) {
        if (m_DomesticCities) object->EditIdentityPressureDomesticOncePerCity(-m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeignOncePerCity(-m_Amount);
    } else {
        if (m_DomesticCities) object->EditIdentityPressureDomestic(-m_Amount);
        else if (m_ForeignCities) object->EditIdentityPressureForeign(-m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects
