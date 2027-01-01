#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abc70
const char * DiplomacyCulturalId::GetTypeName() { return "EFFECT_DIPLOMACY_CULTURAL_ID"; }

// Linux XP2 RVA 0x23abc80
void DiplomacyCulturalId::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23abc90
bool DiplomacyCulturalId::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto& playerStats = object->GetStats();
    int netCityGain = playerStats.GetNumCitiesAnnexed() - playerStats.GetNumCitiesRevolted();
    netCityGain = std::min(m_netCityGainUpperBound, netCityGain);
    netCityGain = std::max(m_netCityGainLowerBound, netCityGain);

    int currentScore = netCityGain * m_netCityGainMultiplier;
    SetModifierValue(currentScore);
    if (currentScore != 0) {
        DiplomacySimpleEffect::Apply(object, modifierId);
    } else {
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x23abd10
bool DiplomacyCulturalId::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x23abd20
bool GameEffects::Effects::DiplomacyCulturalId::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abd30
void DiplomacyCulturalId::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

// Linux XP2 RVA 0x23abd80
bool DiplomacyCulturalId::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_netCityGainUpperBound = args.GetNumericValue("CityGainUpperBound", 3).AsInt();
    m_netCityGainLowerBound = args.GetNumericValue("CityGainLowerBound", 0).AsInt();
    m_netCityGainMultiplier = args.GetNumericValue("ScorePerCity", 3).AsInt();
    return true;
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyCulturalId>> autoregDiplomacyCulturalId;

} // namespace
