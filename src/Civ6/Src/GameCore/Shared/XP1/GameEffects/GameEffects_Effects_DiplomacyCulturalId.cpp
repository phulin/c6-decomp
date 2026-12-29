#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyCulturalId.cpp.h"

// Linux XP2 RVA 0x23abd20
bool GameEffects::Effects::DiplomacyCulturalId::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abc90
bool DiplomacyCulturalId::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto & stats = object->GetStats();
    int netCityGain = stats.GetNumCitiesAnnexed() - stats.GetNumCitiesRevolted();
    if (netCityGain > m_netCityGainUpperBound)
        netCityGain = m_netCityGainUpperBound;
    if (m_netCityGainLowerBound >= netCityGain)
        netCityGain = m_netCityGainLowerBound;
    netCityGain *= m_netCityGainMultiplier;
    SetModifierValue(netCityGain);
    if (netCityGain)
        DiplomacySimpleEffect::Apply(object, modifierId);
    else
        DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23abd10
bool DiplomacyCulturalId::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23abc70
const char * DiplomacyCulturalId::GetTypeName() { return "EFFECT_DIPLOMACY_CULTURAL_ID"; }

// Linux XP2 RVA 0x23abc80
void DiplomacyCulturalId::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436a90
const char * DiplomacyCulturalId::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CULTURAL_ID";
}

// Linux XP2 RVA 0x23abd80
bool DiplomacyCulturalId::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_netCityGainUpperBound = args.GetNumericValue("CityGainUpperBound", 3).AsInt();
    m_netCityGainLowerBound = args.GetNumericValue("CityGainLowerBound", 0).AsInt();
    m_netCityGainMultiplier = args.GetNumericValue("ScorePerCity", 3).AsInt();
    return true;
}

// Linux XP2 RVA 0x23abd30
void DiplomacyCulturalId::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>> autoregDiplomacyCulturalId;
}
