#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Kaitiakitanga.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaKaitiakitanga.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23daca0
const char * DiplomacyAgendaKaitiakitanga::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KAITIAKITANGA"; }

// Linux XP2 RVA 0x23dacb0
void DiplomacyAgendaKaitiakitanga::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dae50
bool DiplomacyAgendaKaitiakitanga::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        const int otherPlayerFeaturesRemoved =
            GetOwner()->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(object->GetID());
        int numActivePlayers = 1;
        int removalRanking = 1;
        bool isActive = otherPlayerFeaturesRemoved > 0;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                if (GetOwner()->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(pkPlayer->GetID()) <=
                    otherPlayerFeaturesRemoved) {
                    ++removalRanking;
                }
            }
        }

        const int subjectForestsAdded =
            GetOwner()->GetStats().GetMetOtherPlayerPlacedForestCount(object->GetID());
        int iTotalForestsAdded = subjectForestsAdded;
        int addedRanking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                const int otherPlayerFeaturesAdded =
                    GetOwner()->GetStats().GetMetOtherPlayerPlacedForestCount(pkPlayer->GetID());
                if (otherPlayerFeaturesAdded > subjectForestsAdded) ++addedRanking;
                iTotalForestsAdded +=
                    GetOwner()->GetStats().GetMetOtherPlayerPlacedForestCount(pkPlayer->GetID());
            }
        }
        isActive = isActive || iTotalForestsAdded > 0;

        const int subjectParksAdded =
            GetOwner()->GetStats().GetMetOtherPlayerParkConstructedCount(object->GetID());
        int iTotalParksAdded = subjectParksAdded;
        int parksRanking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                const int otherPlayerParksAdded =
                    GetOwner()->GetStats().GetMetOtherPlayerParkConstructedCount(pkPlayer->GetID());
                if (otherPlayerParksAdded > subjectParksAdded) ++parksRanking;
                iTotalParksAdded +=
                    GetOwner()->GetStats().GetMetOtherPlayerParkConstructedCount(pkPlayer->GetID());
            }
        }
        isActive = isActive || iTotalParksAdded > 0;

        const int subjectCO2Emissions =
            GameCore::Game::Climate::Manager::Get().GetPlayerCO2Footprint(object->GetID(), false);
        int iTotalCO2 = subjectCO2Emissions;
        int co2Ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                const int otherCO2Emissions =
                    GameCore::Game::Climate::Manager::Get().GetPlayerCO2Footprint(pkPlayer->GetID(), false);
                if (otherCO2Emissions <= subjectCO2Emissions) ++co2Ranking;
                iTotalCO2 +=
                    GameCore::Game::Climate::Manager::Get().GetPlayerCO2Footprint(pkPlayer->GetID(), false);
            }
        }
        isActive = isActive || iTotalCO2 > 0;

        if (numActivePlayers > 1 && isActive) {
            int iFactors = 1;
            int iSummedRanks = removalRanking;
            if (iTotalForestsAdded > 0) {
                ++iFactors;
                iSummedRanks += addedRanking;
            }
            if (iTotalParksAdded > 0) {
                ++iFactors;
                iSummedRanks += parksRanking;
            }
            if (iTotalCO2 > 0) {
                ++iFactors;
                iSummedRanks += co2Ranking;
            }
            const int ranking = iSummedRanks / iFactors;
            const int topCutoff = std::max(1, static_cast<int>((1.0f - m_TopPercentage) * numActivePlayers));
            if (ranking <= topCutoff) {
                diploAdjustment = m_TopRankingDiploMod;
            } else if (static_cast<float>(ranking) >= (1.0f - m_BottomPercentage) * numActivePlayers) {
                diploAdjustment = m_BottomRankingDiploMod;
            }
        }
    }
    SetModifierValue(diploAdjustment);
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23db3c0
bool DiplomacyAgendaKaitiakitanga::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438980
const char * DiplomacyAgendaKaitiakitanga::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KAITIAKITANGA";
}

// Linux XP2 RVA 0x23dacc0
bool DiplomacyAgendaKaitiakitanga::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = args.GetNumericValue("TopPercentage", 60).AsInt() * 0.01f;
    m_BottomPercentage = args.GetNumericValue("BottomPercentage", 40).AsInt() * 0.01f;
    m_TopRankingDiploMod = args.GetNumericValue("TopRankingDiploMod", 8).AsInt();
    m_BottomRankingDiploMod = args.GetNumericValue("BottomRankingDiploMod", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKaitiakitanga>> autoregDiplomacyAgendaKaitiakitanga;
}
