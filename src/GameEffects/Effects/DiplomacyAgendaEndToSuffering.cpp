#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaEndToSuffering.cpp.h"

// Linux XP2 RVA 0x2361aa0
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361600
bool DiplomacyAgendaEndToSuffering::DiplomacySimpleEffect_Initialize(
    const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_fTargetHolySitePercentage =
        args.GetNumericValue("TargetHolySitePercentage", 50).AsFloat() * 0.01f;
    m_fDisappointingHolySitePercentage =
        args.GetNumericValue("DisappointingHolySitePercentage", 25).AsFloat() * 0.01f;
    m_fTargetLargeCityPercentage =
        args.GetNumericValue("TargetLargeCityPercentage", 65).AsFloat() * 0.01f;
    m_fDisappointingLargeCityPercentage =
        args.GetNumericValue("DisappointingLargeCityPercentage", 35).AsFloat() * 0.01f;
    m_iMaxPositiveModifier = args.GetNumericValue("MaxPositiveModifier", 8).AsInt();
    m_iMaxNegativeModifier = args.GetNumericValue("MaxNegativeModifier", -8).AsInt();
    return true;
}

// Linux XP2 RVA 0x2361840
bool DiplomacyAgendaEndToSuffering::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    const int iNumCities = object->GetStats().GetNumCities();
    const bool bIsMajor = object->IsMajor();
    if (iNumCities > 0 && bIsMajor) {
        const uint holySiteHash = GameCore::Utilities::MakeHash("DISTRICT_HOLY_SITE");
        const GameCore::Definition::District * const pAchievementDistrictInfo =
            GameCore::Definitions::GetDistrictDefinitions().Find(holySiteHash);
        if (pAchievementDistrictInfo) {
            const GameCore::DistrictTypes eHolySite =
                GameCore::DistrictTypes(pAchievementDistrictInfo->GetCollectionIndex());
            const int iNumHolySites =
                object->GetStats().GetNumDistrictsOfType(eHolySite, false, true, true);
            const int iAverageCitySize = GameCore::City::Manager::GetGameAverageCitySize();
            int iNumLargeCities = 0;
            GameCore::Player::Cities & kPlayerCities = object->EditCities();
            for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it)
                iNumLargeCities += it->GetPopulation() > iAverageCitySize;

            const float fHolySitePercentage = float(iNumHolySites) / iNumCities;
            const bool bDisappointingHolySites =
                fHolySitePercentage < m_fDisappointingHolySitePercentage;
            const float fLargeCityPercentage = float(iNumLargeCities) / iNumCities;
            const bool bAboveTargetHolySites = fHolySitePercentage > m_fTargetHolySitePercentage;
            const bool bAboveTargetLargeCities = fLargeCityPercentage > m_fTargetLargeCityPercentage;
            const bool bDisappointingLargeCities =
                fLargeCityPercentage < m_fDisappointingLargeCityPercentage;

            if (bDisappointingHolySites && bDisappointingLargeCities)
                diploAdjustment = m_iMaxNegativeModifier;
            else if (bAboveTargetHolySites && bAboveTargetLargeCities)
                diploAdjustment = m_iMaxPositiveModifier;
            else if ((bDisappointingHolySites && !bAboveTargetLargeCities) ||
                     (bDisappointingLargeCities && !bAboveTargetHolySites))
                diploAdjustment = m_iMaxNegativeModifier / 2;
            else if ((bAboveTargetLargeCities && !bDisappointingHolySites) ||
                     (bAboveTargetHolySites && !bDisappointingLargeCities))
                diploAdjustment = m_iMaxPositiveModifier / 2;
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23615e0
const char * DiplomacyAgendaEndToSuffering::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_END_TO_SUFFERING"; }

// Linux XP2 RVA 0x23615f0
void DiplomacyAgendaEndToSuffering::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361a90
bool DiplomacyAgendaEndToSuffering::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433d60
const char * DiplomacyAgendaEndToSuffering::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_END_TO_SUFFERING";
}


// Linux XP2 RVA 0x2361ab0
void DiplomacyAgendaEndToSuffering::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>> autoregDiplomacyAgendaEndToSuffering;
}
