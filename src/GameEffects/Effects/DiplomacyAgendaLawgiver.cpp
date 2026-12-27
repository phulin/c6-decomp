#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/HappinessCollection.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaLawgiver.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db3d0
const char * DiplomacyAgendaLawgiver::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAWGIVER"; }

// Linux XP2 RVA 0x23db3e0
void DiplomacyAgendaLawgiver::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23db8e0
bool DiplomacyAgendaLawgiver::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389b0
const char * DiplomacyAgendaLawgiver::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAWGIVER";
}

// Linux XP2 RVA 0x23db3f0
bool DiplomacyAgendaLawgiver::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 70).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 30).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    m_BonusIfNotOriginalOwner = args.GetNumericValue("BonusIfNotOriginalOwner", 50).AsInt();
    return true;
}

// Linux XP2 RVA 0x23db790
int DiplomacyAgendaLawgiver::ComputeLawgiverStatus(const GameEffects::PlayerReference & object) {
    int iTotalLawgiverPoints = 0;
    int iNumCities = 0;
    for (const GameCore::City::Instance & kCity : object->GetCities()) {
        const GameCore::FixedPoint xLoyalty = kCity.GetCulturalIdentity().GetLoyalty();
        iTotalLawgiverPoints += xLoyalty.AsInt();
        const GameCore::HappinessTypes eHappiness = kCity.GetGrowth().GetHappiness();
        const GameCore::Definition::Happiness * pkHappinessInfo =
            GameCore::Definitions::GetHappinessDefinitions().At(static_cast<unsigned>(eHappiness));
        if (pkHappinessInfo->GetNonFoodYieldModifier().IsValid()) {
            iTotalLawgiverPoints += static_cast<int>(pkHappinessInfo->GetNonFoodYieldModifier().Get());
        }
        if (kCity.GetOriginalOwner() != kCity.GetOwner())
            iTotalLawgiverPoints += m_BonusIfNotOriginalOwner;
        ++iNumCities;
    }
    return iNumCities ? iTotalLawgiverPoints / iNumCities : 0;
}

// Linux XP2 RVA 0x23db5d0
bool DiplomacyAgendaLawgiver::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        (void)ComputeLawgiverStatus(GetOwner());
        const int mainPlayerLawgiver = ComputeLawgiverStatus(object);
        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                if (ComputeLawgiverStatus(pkPlayer) > mainPlayerLawgiver) ++ranking;
            }
        }
        if (numActivePlayers > 1) {
            if (ranking <= std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers))) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (mainPlayerLawgiver < 100 &&
                       ranking >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaLawgiver>> autoregDiplomacyAgendaLawgiver;
}
