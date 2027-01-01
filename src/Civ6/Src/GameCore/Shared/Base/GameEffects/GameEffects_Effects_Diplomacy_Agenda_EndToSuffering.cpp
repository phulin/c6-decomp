#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_EndToSuffering.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23615e0
const char * DiplomacyAgendaEndToSuffering::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_END_TO_SUFFERING"; }

// Linux XP2 RVA 0x23615f0
void DiplomacyAgendaEndToSuffering::GetTypeInfo(GameEffects::TypeInfo &) {}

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
    if (object->IsMajor() && iNumCities > 0) {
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
            for (auto it = kPlayerCities.Begin(); it != kPlayerCities.End(); ++it) {
                if (it->GetPopulation() > iAverageCitySize) ++iNumLargeCities;
            }

            
            const bool bAboveTargetHolySites = (static_cast<float>(iNumHolySites) / static_cast<float>(iNumCities)) > m_fTargetHolySitePercentage;
            const bool bDisappointingHolySites = (static_cast<float>(iNumHolySites) / static_cast<float>(iNumCities)) < m_fDisappointingHolySitePercentage;
            const bool bAboveTargetLargeCities = (static_cast<float>(iNumLargeCities) / static_cast<float>(iNumCities)) > m_fTargetLargeCityPercentage;
            const bool bDisappointingLargeCities = (static_cast<float>(iNumLargeCities) / static_cast<float>(iNumCities)) < m_fDisappointingLargeCityPercentage;

            if (bDisappointingHolySites && bDisappointingLargeCities)
                diploAdjustment = m_iMaxNegativeModifier;
            else if (bAboveTargetHolySites && bAboveTargetLargeCities)
                diploAdjustment = m_iMaxPositiveModifier;
            else if ((bDisappointingHolySites && !bAboveTargetLargeCities) ||
                     (bDisappointingLargeCities && !bAboveTargetHolySites))
                diploAdjustment = m_iMaxNegativeModifier / 2;
            else if ((!bDisappointingHolySites && bAboveTargetLargeCities) ||
                     (!bDisappointingLargeCities && bAboveTargetHolySites))
                diploAdjustment = m_iMaxPositiveModifier / 2;
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2361a90
bool DiplomacyAgendaEndToSuffering::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2361aa0
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361ab0
void DiplomacyAgendaEndToSuffering::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEndToSuffering>> autoregDiplomacyAgendaEndToSuffering;

} // namespace
