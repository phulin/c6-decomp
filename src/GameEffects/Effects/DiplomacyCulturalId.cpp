#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>> autoregDiplomacyCulturalId;
}
